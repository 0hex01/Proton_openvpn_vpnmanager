#include "vpnmanager.h"
#include <QProcess>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QTemporaryFile>
#include <random>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QDebug>
#include <QCoreApplication>
#include <QThread>
#include <QTimer>
#include <QDateTime>

VPNManager::VPNManager(QObject *parent)
    : QObject(parent)
    , m_process(new QProcess(this))
    , m_pingTimer(new QTimer(this))
    , m_state(ConnectionState::Disconnected)
    , m_currentPingTest(0)
    , m_totalPingTests(0)
    , m_testingAllServers(false)
    , m_testInProgress(false)
{
    // Initialize process connections
    connect(m_process, &QProcess::started, this, &VPNManager::onProcessStarted);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &VPNManager::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred, this, &VPNManager::onProcessError);
    connect(m_process, &QProcess::readyReadStandardOutput, this, &VPNManager::onReadyReadStandardOutput);
    connect(m_process, &QProcess::readyReadStandardError, this, &VPNManager::onReadyReadStandardError);
    
    // Initialize ping timer
    m_pingTimer->setSingleShot(true);
    m_pingTimer->setInterval(2000); // 2 second timeout for each ping test
    connect(m_pingTimer, &QTimer::timeout, this, &VPNManager::onPingTimeout);
    
    // Load saved credentials if available
    loadCredentials();
}

VPNManager::~VPNManager()
{
    // Disconnect all signals to prevent any callbacks during destruction
    disconnect();
    
    // Stop any running ping tests
    cleanupPingTest();
    
    // Clean up main process
    if (m_process) {
        m_process->disconnect();
        if (m_process->state() == QProcess::Running) {
            m_process->terminate();
            if (!m_process->waitForFinished(1000)) {
                m_process->kill();
                m_process->waitForFinished(1000);
            }
        }
        delete m_process;
        m_process = nullptr;
    }
    
    // Clean up ping timer
    if (m_pingTimer) {
        m_pingTimer->stop();
        m_pingTimer->deleteLater();
        m_pingTimer = nullptr;
    }
    
    // Clear any remaining data
    m_serversToTest.clear();
    m_pingResults.clear();
}

bool VPNManager::isConnected() const
{
    return m_state == ConnectionState::Connected;
}

VPNManager::ConnectionState VPNManager::connectionState() const
{
    return m_state;
}

QString VPNManager::currentServer() const
{
    return m_currentServer;
}

QString VPNManager::currentProtocol() const
{
    return m_currentProtocol;
}

void VPNManager::setCredentials(const QString &username, const QString &password, const QString &sudoPassword)
{
    m_username = username;
    m_password = password;
    m_sudoPassword = sudoPassword;
    saveCredentials();
}

void VPNManager::clearCredentials()
{
    m_username.clear();
    m_password.clear();
    
    // Remove the credentials file
    QFile::remove(getCredentialFile());
}

bool VPNManager::hasCredentials() const
{
    return !m_username.isEmpty() && !m_password.isEmpty();
}

void VPNManager::connectToServer(const QString &configPath)
{
    // Only check for connected state, not connecting state
    if (m_state == ConnectionState::Connected) {
        emit errorOccurred(tr("Already connected to a server"));
        return;
    }
    
    // If we're in the process of connecting, disconnect first
    if (m_state == ConnectionState::Connecting) {
        disconnectFromServer();
        QTimer::singleShot(1000, this, [this, configPath]() {
            connectToServer(configPath);
        });
        return;
    }
    
    QFileInfo configFile(configPath);
    if (!configFile.exists() || !configFile.isFile()) {
        emit errorOccurred(tr("Configuration file does not exist: %1").arg(configPath));
        return;
    }
    
    // Save current server path
    m_currentServer = configPath;
    emit outputReceived(tr("Connecting to server: %1").arg(QFileInfo(configPath).fileName()));
    m_currentProtocol = configFile.dir().dirName();
    setConnectionState(ConnectionState::Connecting);
    
    // Check if we have credentials
    if (m_username.isEmpty() || m_password.isEmpty()) {
        emit credentialsRequested();
        // If still no credentials after the request, fail
        if (m_username.isEmpty() || m_password.isEmpty()) {
            setConnectionState(ConnectionState::Error);
            emit errorOccurred(tr("No credentials provided"));
            return;
        }
    }
    
    // Save credentials for future use
    saveCredentials();
    
    // Prepare the OpenVPN command with enhanced TLS settings
    QStringList arguments;
    arguments << "--config" << configPath
              << "--auth-user-pass"
              << "--auth-retry" << "nointeract"
              << "--auth-nocache"
              << "--connect-retry" << "10" << "60"  // More retries with longer delay
              << "--connect-timeout" << "30"        // Increased timeout
              << "--tun-mtu" << "1500"
              << "--mssfix" << "1450"
              << "--ping" << "10"
              << "--ping-restart" << "60"
              << "--ping-timer-rem"
              << "--reneg-sec" << "0"
              << "--script-security" << "2"
              << "--remote-cert-tls" << "server"
              
              // Try multiple cipher options in order of preference
              << "--data-ciphers" << "AES-256-GCM:AES-128-GCM:CHACHA20-POLY1305:AES-256-CBC:AES-128-CBC"
              << "--cipher" << "AES-256-GCM"
              
              // TLS settings
              << "--tls-cipher" << "DEFAULT"
              << "--tls-version-min" << "1.2"
              << "--tls-version-max" << "1.3"
              << "--tls-timeout" << "15"            // Increased TLS timeout
              << "--hand-window" << "120"           // Increased handshake window
              << "--tls-client"
              << "--remote-cert-tls" << "server"
              
              // Removed verify-x509-name to simplify certificate verification
              << "--persist-key"
              << "--persist-tun"
              << "--nobind"
              << "--dev" << "tun"
              << "--dev-type" << "tun"
              << "--verb" << "4"                    // Increased verbosity
              
              // Add more reliability options
              << "--sndbuf" << "0"
              << "--rcvbuf" << "0"
              << "--txqueuelen" << "1000"
              << "--tun-mtu-extra" << "32";
    
    // Create a secure temporary file for credentials
    QString authFilePath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/vpn_auth_" + 
                          QString::number(QDateTime::currentSecsSinceEpoch()) + ".txt";
    
    QFile authFile(authFilePath);
    if (authFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&authFile);
        out << m_username << "\n" << m_password << "\n";
        authFile.close();
        
        // Set permissions to read/write for user only
        authFile.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
        
        // Add to arguments
        arguments << "--auth-user-pass" << authFilePath;
        
        // Schedule the file for deletion when the process ends
        connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [authFilePath]() {
                    QFile::remove(authFilePath);
                });
    } else {
        emit errorOccurred(tr("Failed to create authentication file"));
        return;
    }
    
    // Start the OpenVPN process with sudo
    QString program = "sudo";
    QStringList args;
    args << "openvpn" << arguments;
    
    // Clear any existing process state
    if (m_process) {
        disconnectFromServer();
    }
    
    // Create a new process
    m_process = new QProcess(this);
    m_process->setProcessChannelMode(QProcess::MergedChannels);
    
    // Set up environment
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    m_process->setProcessEnvironment(env);
    
    // Connect signals
    connect(m_process, &QProcess::started, this, &VPNManager::onProcessStarted);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &VPNManager::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred,
            this, &VPNManager::onProcessError);
    
    // Handle process output
    connect(m_process, &QIODevice::readyRead, this, [this]() {
        try {
            while (m_process->canReadLine()) {
                QString line = QString::fromUtf8(m_process->readLine()).trimmed();
                if (!line.isEmpty()) {
                    emit outputReceived(line);
                    
                    // Check for successful connection
                    if (line.contains("Initialization Sequence Completed")) {
                        emit outputReceived("Successfully connected to VPN");
                        setConnectionState(ConnectionState::Connected);
                    }
                    // Handle authentication errors
                    else if (line.contains("AUTH_FAILED")) {
                        emit errorOccurred(tr("Authentication failed. Please check your credentials."));
                        disconnectFromServer();
                    }
                    // Handle TLS and connection errors
                    else if (line.contains("TLS Error:", Qt::CaseInsensitive) ||
                             line.contains("TLS handshake failed", Qt::CaseInsensitive) ||
                             line.contains("TLS key negotiation failed", Qt::CaseInsensitive) ||
                             line.contains("TLS Error: TLS key negotiation failed", Qt::CaseInsensitive)) {
                        static QHash<QString, int> tlsErrorCount;
                        QString serverKey = QFileInfo(m_currentServer).fileName();
                        tlsErrorCount[serverKey]++;
                        
                        emit errorOccurred(tr("TLS Error (%1/3): %2").arg(tlsErrorCount[serverKey]).arg(line));
                        
                        // After 3 TLS errors with the same server, try the next best server
                        if (tlsErrorCount[serverKey] >= 3) {
                            emit errorOccurred(tr("Too many TLS errors, trying next server..."));
                            QTimer::singleShot(1000, this, [this]() {
                                disconnectFromServer();
                                if (!m_serversToTest.isEmpty()) {
                                    QString nextServer = m_serversToTest.takeFirst();
                                    QTimer::singleShot(1000, this, [this, nextServer]() {
                                        connectToServer(nextServer);
                                    });
                                }
                            });
                        }
                    }
                    // Handle other connection errors
                    else if (line.contains("connection failed", Qt::CaseInsensitive) || 
                             line.contains("fatal error", Qt::CaseInsensitive) ||
                             line.contains("exiting due to fatal error", Qt::CaseInsensitive)) {
                        emit errorOccurred(tr("Connection error: ") + line);
                        QTimer::singleShot(1000, this, &VPNManager::disconnectFromServer);
                    }
                }
            }
        } catch (const std::exception& e) {
            emit errorOccurred(tr("Error processing OpenVPN output: ") + QString::fromUtf8(e.what()));
        } catch (...) {
            emit errorOccurred(tr("Unknown error processing OpenVPN output"));
        }
    });
    
    // Start the OpenVPN process
    emit outputReceived("Starting OpenVPN process...");
    m_process->start(program, args);
    
    if (!m_process->waitForStarted(5000)) {
        emit errorOccurred(tr("Failed to start OpenVPN: ") + m_process->errorString());
        m_process->deleteLater();
        m_process = nullptr;
        setConnectionState(ConnectionState::Error);
        return;
    }
    
    // Set a connection timeout
    QTimer::singleShot(30000, this, [this]() {
        if (m_state == ConnectionState::Connecting) {
            emit errorOccurred(tr("Connection attempt timed out after 30 seconds"));
            disconnectFromServer();
        }
    });
}

void VPNManager::disconnectFromServer()
{
    if (m_state == ConnectionState::Disconnected || m_state == ConnectionState::Disconnecting) {
        return;
    }
    
    setConnectionState(ConnectionState::Disconnecting);
    
    // Clean up any running ping tests first
    cleanupPingTest();
    
    // If we have a running process, try to terminate it gracefully
    if (m_process && m_process->state() == QProcess::Running) {
        // Disconnect the finished signal to prevent reentrancy
        disconnect(m_process, &QProcess::finished, this, &VPNManager::onProcessFinished);
        disconnect(m_process, &QProcess::errorOccurred, this, &VPNManager::onProcessError);
        
        // Send SIGTERM to the process
        m_process->terminate();
        
        // Wait for the process to finish, but don't block for too long
        if (!m_process->waitForFinished(1000)) {
            // If it's still running, force kill it
            m_process->kill();
            m_process->waitForFinished(1000);
        }
    }
    
    // Clean up the process
    if (m_process) {
        m_process->deleteLater();
        m_process = new QProcess(this);  // Create a new process for future use
        
        // Reconnect signals for the new process
        connect(m_process, &QProcess::started, this, &VPNManager::onProcessStarted);
        connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, &VPNManager::onProcessFinished);
        connect(m_process, &QProcess::errorOccurred, this, &VPNManager::onProcessError);
        connect(m_process, &QProcess::readyReadStandardOutput, 
                this, &VPNManager::onReadyReadStandardOutput);
        connect(m_process, &QProcess::readyReadStandardError, 
                this, &VPNManager::onReadyReadStandardError);
    }
    
    // Clean up any ping processes
    for (QProcess *pingProcess : qAsConst(m_pingProcesses)) {
        if (pingProcess) {
            pingProcess->disconnect();
            if (pingProcess->state() == QProcess::Running) {
                pingProcess->terminate();
                pingProcess->waitForFinished(100);
            }
            pingProcess->deleteLater();
        }
    }
    m_pingProcesses.clear();
    
    // Reset network settings if needed
    QProcess::startDetached("sudo", {"ip", "link", "set", "tun0", "down"});
    QProcess::startDetached("sudo", {"ip", "tuntap", "del", "dev", "tun0"});
    
    // Set final disconnected state
    setConnectionState(ConnectionState::Disconnected);
}

QStringList VPNManager::getAvailableProtocols() const
{
    QStringList protocols;
    QDir baseDir(getVpnBaseDir());
    
    // Check for standard protocol directories
    if (baseDir.exists("tcp_configs")) protocols << "TCP";
    if (baseDir.exists("udp_configs")) protocols << "UDP";
    if (baseDir.exists("secure_tcp_configs")) protocols << "Secure TCP";
    if (baseDir.exists("secure_udp_configs")) protocols << "Secure UDP";
    
    return protocols;
}


QString VPNManager::getProtocolDirName(const QString &displayName) const
{
    // Map display names to directory names
    static const QMap<QString, QString> protocolMap = {
        {"TCP", "tcp_configs"},
        {"UDP", "udp_configs"},
        {"Secure TCP", "secure_tcp_configs"},
        {"Secure UDP", "secure_udp_configs"}
    };
    
    return protocolMap.value(displayName, displayName);
}

void VPNManager::findFastestServer(const QString &protocol, int testCount)
{
    if (m_testInProgress) {
        emit outputReceived(tr("A test is already in progress."));
        return;
    }
    
    // Clear previous test data
    cleanupPingTest();
    
    // Get the protocol directory
    QString protocolDirName = getProtocolDirName(protocol);
    QDir protocolDir(QDir(getVpnBaseDir()).filePath(protocolDirName));
    if (!protocolDir.exists()) {
        emit errorOccurred(tr("Protocol directory not found: %1").arg(protocolDir.path()));
        return;
    }
    
    // Get all available server files
    QStringList serverFiles = protocolDir.entryList({"*.ovpn", "*.conf"}, QDir::Files);
    if (serverFiles.isEmpty()) {
        emit errorOccurred(tr("No server configurations found for %1").arg(protocol));
        return;
    }
    
    // Shuffle the server list to get random servers
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(serverFiles.begin(), serverFiles.end(), g);
    
    // Take up to testCount servers, or all if fewer are available
    int count = qMin(testCount, serverFiles.size());
    for (int i = 0; i < count; ++i) {
        m_serversToTest.append(protocolDir.filePath(serverFiles[i]));
    }
    
    // Initialize test state
    m_pingResults.clear();
    m_currentPingTest = 0;
    m_testInProgress = true;
    m_testingAllServers = false;  // Don't auto-connect, just show results
    m_totalPingTests = m_serversToTest.size();
    
    emit outputReceived(tr("Testing ping times for %1 random servers...").arg(m_totalPingTests));
    emit pingTestStarted(m_totalPingTests);
    
    // Start the first batch of pings
    startNextPingBatch();
}

void VPNManager::testAllServers(const QString &protocol)
{
    // Clear any existing ping tests
    cleanupPingTest();
    
    // Convert display name to directory name
    QString protocolDirName = getProtocolDirName(protocol);
    QDir protocolDir(QDir(getVpnBaseDir()).filePath(protocolDirName));
    if (!protocolDir.exists()) {
        emit errorOccurred(tr("Protocol directory not found: %1").arg(protocolDir.path()));
        return;
    }
    
    // Get all .ovpn files in the protocol directory
    QFileInfoList configFiles = protocolDir.entryInfoList({"*.ovpn"}, QDir::Files);
    if (configFiles.isEmpty()) {
        emit errorOccurred(tr("No VPN configuration files found in %1").arg(protocolDir.path()));
        return;
    }
    
    m_serversToTest.clear();
    for (const QFileInfo &fileInfo : configFiles) {
        // Skip the current server if we're connected
        if (m_state == ConnectionState::Connected && fileInfo.absoluteFilePath() == m_currentServer) {
            continue;
        }
        m_serversToTest.append(fileInfo.absoluteFilePath());
    }
    
    if (m_serversToTest.isEmpty()) {
        emit errorOccurred(tr("No servers available to test"));
        return;
    }
    
    m_totalPingTests = m_serversToTest.size();
    m_currentPingTest = 0;
    m_testingAllServers = true;
    
    emit outputReceived(tr("Starting ping tests for %1 servers...").arg(m_totalPingTests));
    emit pingTestStarted(m_totalPingTests);
    
    // Start the first batch of ping tests
    startNextPingBatch();
}

void VPNManager::onProcessStarted()
{
    setConnectionState(ConnectionState::Connecting);
}

void VPNManager::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitStatus);
    
    // Only process if we're not already in a disconnecting state
    if (m_state != ConnectionState::Disconnecting) {
        if (exitCode != 0) {
            // Unexpected termination
            setConnectionState(ConnectionState::Error);
            QString errorMsg = tr("VPN process exited with code %1").arg(exitCode);
            
            // Try to get the last error output
            if (m_process) {
                QString errorOutput = QString::fromUtf8(m_process->readAllStandardError());
                if (!errorOutput.isEmpty()) {
                    errorMsg += "\n" + errorOutput;
                }
            }
            
            emit errorOccurred(errorMsg);
        } else {
            // Normal termination
            setConnectionState(ConnectionState::Disconnected);
        }
    }
    
    // Clean up the process
    if (m_process) {
        m_process->deleteLater();
        m_process = nullptr;
    }
}

void VPNManager::onProcessError(QProcess::ProcessError error)
{
    Q_UNUSED(error);
    
    if (m_state != ConnectionState::Disconnecting) {
        setConnectionState(ConnectionState::Error);
        emit errorOccurred(tr("VPN process error: %1").arg(m_process->errorString()));
    }
}

void VPNManager::onReadyReadStandardOutput()
{
    QString output = QString::fromUtf8(m_process->readAllStandardOutput());
    emit outputReceived(output);
    
    // Check for successful connection
    if (output.contains("Initialization Sequence Completed") || 
        output.contains("Initialization Sequence Completed with errors")) {
        setConnectionState(ConnectionState::Connected);
    }
    // Check for authentication prompts
    else if (output.contains("Enter Auth Username:") || output.contains("Username:")) {
        m_process->write((m_username + "\n").toUtf8());
        m_process->waitForBytesWritten();
    }
    else if (output.contains("Enter Auth Password:") || output.contains("Password:")) {
        QTimer::singleShot(100, this, [this]() {
            m_process->write((m_password + "\n").toUtf8());
            m_process->waitForBytesWritten();
        });
    }
    // Check for authentication failures
    else if (output.contains("AUTH_FAILED") || 
             output.contains("auth-failure") ||
             output.contains("connection failed")) {
        emit errorOccurred(tr("Authentication failed. Please check your username and password."));
        clearCredentials();
        disconnectFromServer();
        emit credentialsRequested();
    }
    // Check for connection errors
    else if (output.contains("connection timeout") ||
             output.contains("TLS Error") ||
             output.contains("TLS handshake failed")) {
        emit errorOccurred(tr("Connection error: ") + output.simplified());
        disconnectFromServer();
    }
}

void VPNManager::onReadyReadStandardError()
{
    QString error = QString::fromUtf8(m_process->readAllStandardError());
    emit errorOccurred(error);
}

void VPNManager::onPingFinished(QProcess *process, int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitStatus);
    
    // Get the server path for this ping process
    QString serverPath = m_pingProcessMap.value(process);
    
    // Clean up the process first to prevent memory leaks
    process->deleteLater();
    m_pingProcesses.removeAll(process);
    m_pingProcessMap.remove(process);
    
    if (exitCode == 0) {
        // Read the output and extract the average ping time
        QByteArray output = process->readAllStandardOutput();
        processPingOutput(serverPath, QString::fromUtf8(output));
    } else {
        // Mark as failed
        processPingFinished(serverPath, -1);
    }
    
    // Always process the next batch if we have more servers to test
    if (m_currentPingTest < m_serversToTest.size() || !m_pingProcesses.isEmpty()) {
        startNextPingBatch();
    }
}

void VPNManager::onPingTimeout()
{
    // Kill any ping processes that are still running
    for (QProcess *pingProcess : qAsConst(m_pingProcesses)) {
        if (pingProcess->state() == QProcess::Running) {
            pingProcess->kill();
        }
    }
    
    // Process any remaining servers
    while (m_currentPingTest < m_serversToTest.size()) {
        QString serverPath = m_serversToTest[m_currentPingTest++];
        processPingFinished(serverPath, -1);
    }
}

void VPNManager::setConnectionState(ConnectionState state)
{
    if (m_state != state) {
        m_state = state;
        emit connectionStateChanged(state);
    }
}

QString VPNManager::getHostnameFromConfig(const QString &serverPath)
{
    QFile configFile(serverPath);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit errorOccurred(tr("Failed to open config file: %1").arg(serverPath));
        return QString();
    }
    
    QTextStream in(&configFile);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.startsWith("remote ", Qt::CaseInsensitive)) {
            QStringList parts = line.split(' ', Qt::SkipEmptyParts);
            if (parts.size() >= 2) {
                return parts[1];
            }
        }
    }
    
    emit errorOccurred(tr("Could not find remote host in config file: %1").arg(serverPath));
    return QString();
}

void VPNManager::startPingTest(const QString &serverPath)
{
    QString hostname = getHostnameFromConfig(serverPath);
    if (hostname.isEmpty()) {
        processPingFinished(serverPath, -1);
        return;
    }
    
    // Create a new ping process
    QProcess *pingProcess = new QProcess(this);
    m_pingProcesses.append(pingProcess);
    m_pingProcessMap[pingProcess] = serverPath;
    
    connect(pingProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, pingProcess](int exitCode, QProcess::ExitStatus exitStatus) {
                onPingFinished(pingProcess, exitCode, exitStatus);
            });
    
    // Start ping with reduced count and timeout for faster testing
    // -c 2: send 2 packets (reduced from 3)
    // -W 1: wait max 1 second for each response (reduced from 2)
    // -n: numeric output only (faster, no DNS resolution)
    pingProcess->start("ping", QStringList() << "-n" << "-c" << "2" << "-W" << "1" << hostname);
    
    // Start/restart the timeout timer when starting new pings
    if (!m_pingTimer->isActive()) {
        m_pingTimer->start();
    }
}

void VPNManager::startNextPingBatch()
{
    qDebug() << "Starting ping batch. Current test:" << m_currentPingTest << "of" << m_serversToTest.size() 
             << "Active pings:" << m_pingProcesses.size() << "Results:" << m_pingResults.size();
    
    // If we've tested all servers but still have pings in progress, wait for them
    if (m_currentPingTest >= m_serversToTest.size()) {
        // If no pings are active, we're done testing
        if (m_pingProcesses.isEmpty()) {
            processAllPingsComplete();
        }
        return;
    }
    
    // Start new pings if we have capacity and more servers to test
    while (m_pingProcesses.size() < MAX_PARALLEL_PINGS && m_currentPingTest < m_serversToTest.size()) {
        QString serverPath = m_serversToTest[m_currentPingTest];
        
        // Only start a new ping if we don't already have a result for this server
        if (!m_pingResults.contains(serverPath)) {
            qDebug() << "Starting ping test for" << QFileInfo(serverPath).fileName() 
                     << "(Test" << (m_currentPingTest + 1) << "of" << m_serversToTest.size() << ")";
            
            startPingTest(serverPath);
            emit pingTestProgress(m_pingResults.size() + m_pingProcesses.size(), m_totalPingTests);
            
            // Small delay to prevent overwhelming the system
            QThread::msleep(50);
        }
        
        m_currentPingTest++;
    }
    
    // If we still have capacity but haven't started all tests, schedule the next batch
    if (m_pingProcesses.size() < MAX_PARALLEL_PINGS && m_currentPingTest < m_serversToTest.size()) {
        QTimer::singleShot(100, this, &VPNManager::startNextPingBatch);
    }
}

void VPNManager::processAllPingsComplete()
{
    if (m_pingResults.isEmpty()) {
        emit outputReceived(tr("No valid ping results received."));
        cleanupPingTest();
        return;
    }

    // Find the server with the lowest ping time
    QString fastestServer;
    int minPing = std::numeric_limits<int>::max();
    
    for (auto it = m_pingResults.constBegin(); it != m_pingResults.constEnd(); ++it) {
        if (it.value() < minPing) {
            minPing = it.value();
            fastestServer = it.key();
        }
    }
    
    if (!fastestServer.isEmpty()) {
        emit outputReceived(tr("Fastest server found: %1 (ping: %2 ms)")
                          .arg(QFileInfo(fastestServer).fileName())
                          .arg(minPing));
        emit fastestServerFound(fastestServer, minPing);
    } else {
        emit outputReceived(tr("Could not determine fastest server."));
    }
    
    cleanupPingTest();
}

void VPNManager::processPingFinished(const QString &serverPath, int exitCode)
{
    qDebug() << "Ping finished for" << QFileInfo(serverPath).fileName() 
             << "exit code:" << exitCode << "Active pings:" << m_pingProcesses.size();
    
    // Add to results even if it's a failure (with -1 ping time)
    if (exitCode == 0) {
        // The actual ping time is set in processPingOutput
        if (!m_pingResults.contains(serverPath)) {
            m_pingResults[serverPath] = -1; // Default value in case processPingOutput wasn't called
        }
    } else {
        m_pingResults[serverPath] = -1;
    }
    
    // Update progress
    int completedTests = m_pingResults.size();
    emit pingTestProgress(completedTests, m_totalPingTests);
    
    // If we've tested all servers and this was the last ping to complete
    if (m_currentPingTest >= m_serversToTest.size() && m_pingProcesses.size() <= 1) {
        // Current process is still in the list, so we're done
        processAllPingsComplete();
    } else if (m_pingProcesses.size() <= 1) {
        // Start next batch if we have more servers to test
        startNextPingBatch();
    }
    
    // If all pings are done, find the fastest server
    if (m_pingProcesses.isEmpty() && m_currentPingTest >= m_serversToTest.size()) {
        if (m_testInProgress) {  // Only process results if we're still in a test
            emit outputReceived(tr("Ping tests completed. Finding fastest server..."));
            
            if (m_pingResults.isEmpty()) {
                emit errorOccurred(tr("No servers responded to ping"));
                cleanupPingTest();
                return;
            }
            
            // Find the server with the lowest ping time
            QString fastestServer;
            int minPing = INT_MAX;
            
            for (auto it = m_pingResults.constBegin(); it != m_pingResults.constEnd(); ++it) {
                if (it.value() > 0 && it.value() < minPing) {
                    minPing = it.value();
                    fastestServer = it.key();
                }
            }
            
            if (fastestServer.isEmpty()) {
                emit errorOccurred(tr("Could not determine fastest server"));
                cleanupPingTest();
                return;
            }
            
            QString serverName = QFileInfo(fastestServer).fileName();
            emit fastestServerFound(serverName, minPing);
            emit outputReceived(tr("Ping tests complete. Best server: %1 (%2 ms)")
                              .arg(serverName)
                              .arg(minPing));
            
            // Only proceed if we're not already connected to this server and we're in testing mode
            if (m_testingAllServers) {
                if (m_state == ConnectionState::Connected && m_currentServer != fastestServer) {
                    // If already connected to a different server, disconnect first
                    disconnectFromServer();
                    QTimer::singleShot(1000, this, [this, fastestServer]() {
                        emit outputReceived(tr("Connecting to fastest server..."));
                        connectToServer(fastestServer);
                    });
                } else if (m_state != ConnectionState::Connected) {
                    emit outputReceived(tr("Connecting to fastest server..."));
                    connectToServer(fastestServer);
                } else {
                    emit outputReceived(tr("Already connected to the fastest server"));
                }
            }
            
            cleanupPingTest();
            m_testInProgress = false;
        }
    } else if (m_currentPingTest < m_serversToTest.size()) {
        // Start next batch of pings if we have more servers to test
        QTimer::singleShot(0, this, &VPNManager::startNextPingBatch);
    }
}

void VPNManager::processPingOutput(const QString &serverPath, const QString &output)
{
    // Parse ping output to get average ping time
    // Example output: "rtt min/avg/max/mdev = 12.345/23.456/34.567/8.901 ms"
    QRegularExpression pingRegex("min/avg/max/mdev = \\d+\\.?\\d*/(\\d+\\.?\\d*)/\\d+\\.?\\d*/\\d+\\.?\\d*");
    QRegularExpressionMatch match = pingRegex.match(output);
    
    if (match.hasMatch()) {
        bool ok;
        float pingTime = match.captured(1).toFloat(&ok);
        if (ok) {
            int roundedPing = qRound(pingTime);
            m_pingResults[serverPath] = roundedPing;
            
            // Only log successful pings to reduce noise
            if (roundedPing > 0) {
                emit outputReceived(tr("%1: %2 ms").arg(QFileInfo(serverPath).fileName())
                                                 .arg(roundedPing));
            }
        }
    } else {
        // Try alternative format: "round-trip min/avg/max/stddev = 12.345/23.456/34.567/8.901 ms"
        QRegularExpression altPingRegex("round-trip min/avg/max/stddev = \\d+\\.?\\d*/(\\d+\\.?\\d*)/\\d+\\.?\\d*/\\d+\\.?\\d*");
        QRegularExpressionMatch altMatch = altPingRegex.match(output);
        
        if (altMatch.hasMatch()) {
            bool ok;
            float pingTime = altMatch.captured(1).toFloat(&ok);
            if (ok) {
                int roundedPing = qRound(pingTime);
                m_pingResults[serverPath] = roundedPing;
                
                if (roundedPing > 0) {
                    emit outputReceived(tr("%1: %2 ms").arg(QFileInfo(serverPath).fileName())
                                                     .arg(roundedPing));
                }
            }
        }
    }
    processPingFinished(serverPath, 0);
}

void VPNManager::cleanupPingTest()
{
    m_testInProgress = false;
    
    // Stop the ping timer if it's running
    if (m_pingTimer && m_pingTimer->isActive()) {
        m_pingTimer->stop();
    }
    
    // Clean up all ping processes
    for (QProcess *pingProcess : qAsConst(m_pingProcesses)) {
        if (!pingProcess) continue;
        
        // Disconnect all signals to prevent callbacks
        pingProcess->disconnect();
        
        // Try to terminate gracefully, then kill if needed
        if (pingProcess->state() == QProcess::Running) {
            pingProcess->terminate();
            if (!pingProcess->waitForFinished(100)) {
                pingProcess->kill();
                pingProcess->waitForFinished(100);
            }
        }
        
        // Schedule for deletion
        pingProcess->deleteLater();
    }
    
    m_pingProcesses.clear();
    m_pingProcessMap.clear();
    m_pingResults.clear();
    m_serversToTest.clear();
    m_currentPingTest = 0;
    m_totalPingTests = 0;
}

void VPNManager::saveCredentials()
{
    if (m_username.isEmpty() || m_password.isEmpty()) {
        return;
    }
    
    QFile file(getCredentialFile());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Failed to open credentials file for writing:" << file.errorString();
        return;
    }
    
    QTextStream out(&file);
    out << m_username << "\n" << m_password;
    file.close();
    
    // Set restrictive permissions
    file.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
}

void VPNManager::loadCredentials()
{
    QFile file(getCredentialFile());
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    
    QTextStream in(&file);
    m_username = in.readLine();
    m_password = in.readLine();
    file.close();
}

QString VPNManager::getConfigDir() const
{
    // Create config directory if it doesn't exist
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir dir(configDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return configDir;
}

QString VPNManager::getCredentialFile() const
{
    return QDir(getConfigDir()).filePath("vpn_credentials.dat");
}

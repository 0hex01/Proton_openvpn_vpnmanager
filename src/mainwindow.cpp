#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QInputDialog>
#include <QRandomGenerator>
#include <QTimer>
#include <QScrollBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_vpnManager(new VPNManager(this))
    , m_autoSwitchTimer(new QTimer(this))
{
    ui->setupUi(this);
    
    // Set window properties
    setWindowTitle("VPN Manager");
    resize(800, 600);
    
    // Set window icon with multiple sizes
    QIcon appIcon;
    appIcon.addFile(":/icons/resources/icons/vpnman-16x16.png", QSize(16, 16));
    appIcon.addFile(":/icons/resources/icons/vpnman-32x32.png", QSize(32, 32));
    appIcon.addFile(":/icons/resources/icons/vpnman-48x48.png", QSize(48, 48));
    appIcon.addFile(":/icons/resources/icons/vpnman-64x64.png", QSize(64, 64));
    appIcon.addFile(":/icons/resources/icons/vpnman-128x128.png", QSize(128, 128));
    appIcon.addFile(":/icons/resources/icons/vpnman-256x256.png", QSize(256, 256));
    
    setWindowIcon(appIcon);
    QApplication::setWindowIcon(appIcon);
    
    // Set application style to ensure proper icon display
    setStyleSheet("QMainWindow::icon { width: 32px; height: 32px; }");
    
    // Setup UI connections
    setupConnections();
    
    // Load saved settings
    loadSettings();
    
    // Start with disconnected state
    updateUI();
    
    // Set up auto-switch timer
    m_autoSwitchTimer->setSingleShot(true);
    connect(m_autoSwitchTimer, &QTimer::timeout, this, &MainWindow::updateAutoSwitchTimer);
    
    // Load server list
    loadServerList();
}

MainWindow::~MainWindow()
{
    saveSettings();
    delete ui;
}

void MainWindow::setupConnections()
{
    // UI connections
    connect(ui->protocolCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onProtocolChanged);
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectClicked);
    connect(ui->fastestButton, &QPushButton::clicked, this, &MainWindow::onConnectFastestClicked);
    connect(ui->clearCredsButton, &QPushButton::clicked, this, &MainWindow::onClearCredentialsClicked);
    connect(ui->autoSwitchCheck, &QCheckBox::toggled, this, &MainWindow::onAutoSwitchToggled);
    connect(ui->serverList, &QListWidget::itemClicked, this, &MainWindow::onServerSelected);
    
    // VPN Manager connections
    connect(m_vpnManager, &VPNManager::connectionStateChanged,
            this, &MainWindow::onVpnStateChanged);
    connect(m_vpnManager, &VPNManager::outputReceived,
            this, &MainWindow::onVpnOutput);
    connect(m_vpnManager, &VPNManager::errorOccurred,
            this, &MainWindow::onVpnError);
    connect(m_vpnManager, &VPNManager::fastestServerFound,
            this, &MainWindow::onFastestServerFound);
    connect(m_vpnManager, &VPNManager::pingTestProgress,
            this, &MainWindow::onPingTestProgress);
    connect(m_vpnManager, &VPNManager::credentialsRequested, this, [this]() {
        bool ok;
        QString username = QInputDialog::getText(this, tr("Enter Credentials"),
                                               tr("Username:"), QLineEdit::Normal,
                                               QString(), &ok);
        if (!ok) return;
        
        QString password = QInputDialog::getText(this, tr("Enter Credentials"),
                                               tr("Password:"), QLineEdit::Password,
                                               QString(), &ok);
        if (ok) {
            m_vpnManager->setCredentials(username, password);
        }
    });
}

void MainWindow::updateUI()
{
    bool connected = m_vpnManager->isConnected();
    bool canConnect = !connected && ui->serverList->currentItem() != nullptr;
    
    ui->connectButton->setEnabled(canConnect);
    ui->fastestButton->setEnabled(!connected && ui->protocolCombo->currentIndex() >= 0);
    ui->disconnectButton->setEnabled(connected);
    ui->protocolCombo->setEnabled(!connected);
    ui->serverList->setEnabled(!connected);
    ui->autoSwitchCheck->setEnabled(connected);
    
    if (connected) {
        ui->statusLabel->setText(tr("Connected to %1").arg(m_vpnManager->currentServer()));
    } else {
        ui->statusLabel->setText(tr("Disconnected"));
    }
}

void MainWindow::loadServerList()
{
    // Clear existing items
    ui->protocolCombo->clear();
    
    // Get available protocols from the manager
    QStringList protocols = m_vpnManager->getAvailableProtocols();
    
    if (protocols.isEmpty()) {
        QMessageBox::warning(this, tr("No VPN Configurations"),
                           tr("No valid VPN configurations found in %1.\n"
                              "Please ensure you have .ovpn files in the protocol directories.")
                           .arg(m_vpnManager->getVpnBaseDir()));
        return;
    }
    
    // Add protocols to the combo box
    ui->protocolCombo->addItems(protocols);
    
    // Select the first protocol by default
    if (ui->protocolCombo->count() > 0) {
        ui->protocolCombo->setCurrentIndex(0);
    }
}

void MainWindow::saveSettings()
{
    QSettings settings;
    settings.setValue("window/geometry", saveGeometry());
    settings.setValue("window/state", saveState());
    settings.setValue("autoSwitch", ui->autoSwitchCheck->isChecked());
    settings.setValue("lastProtocol", ui->protocolCombo->currentText());
}

void MainWindow::loadSettings()
{
    QSettings settings;
    restoreGeometry(settings.value("window/geometry").toByteArray());
    restoreState(settings.value("window/state").toByteArray());
    ui->autoSwitchCheck->setChecked(settings.value("autoSwitch", false).toBool());
    
    QString lastProtocol = settings.value("lastProtocol").toString();
    if (!lastProtocol.isEmpty()) {
        int index = ui->protocolCombo->findText(lastProtocol);
        if (index >= 0) {
            ui->protocolCombo->setCurrentIndex(index);
        }
    }
}

void MainWindow::onProtocolChanged(int index)
{
    if (index < 0) {
        ui->serverList->clear();
        return;
    }
    
    QString protocol = ui->protocolCombo->currentText();
    QString protocolDirName = m_vpnManager->getProtocolDirName(protocol);
    QString protocolPath = QDir(m_vpnManager->getVpnBaseDir()).filePath(protocolDirName);
    
    QDir protocolDir(protocolPath);
    QFileInfoList configFiles = protocolDir.entryInfoList({"*.ovpn"}, QDir::Files);
    
    ui->serverList->clear();
    
    if (configFiles.isEmpty()) {
        QListWidgetItem *item = new QListWidgetItem(tr("No .ovpn files found in %1").arg(protocolDirName));
        item->setFlags(item->flags() & ~Qt::ItemIsEnabled);
        ui->serverList->addItem(item);
        return;
    }
    
    // Sort files by name for better UX
    std::sort(configFiles.begin(), configFiles.end(), 
             [](const QFileInfo &a, const QFileInfo &b) {
                 return a.fileName().compare(b.fileName(), Qt::CaseInsensitive) < 0;
             });
    
    for (const QFileInfo &fileInfo : configFiles) {
        // Clean up the display name by removing the .ovpn extension and any common prefixes
        QString displayName = fileInfo.fileName();
        displayName.chop(5); // Remove .ovpn
        
        // Remove common prefixes like 'us-' or 'uk-'
        int dashIndex = displayName.indexOf('-');
        if (dashIndex > 0) {
            displayName = displayName.mid(dashIndex + 1);
        }
        
        // Replace underscores with spaces and capitalize first letters
        displayName = displayName.replace('_', ' ');
        displayName[0] = displayName[0].toUpper();
        
        QListWidgetItem *item = new QListWidgetItem(displayName);
        item->setToolTip(fileInfo.fileName());
        item->setData(Qt::UserRole, fileInfo.absoluteFilePath());
        item->setData(Qt::UserRole + 1, fileInfo.fileName());
        ui->serverList->addItem(item);
    }
    
    // Save the last used protocol
    QSettings settings;
    settings.setValue("lastProtocol", protocol);
    
    updateUI();
}

void MainWindow::onDisconnectClicked()
{
    // Stop auto-switch timer if running
    if (m_autoSwitchTimer->isActive()) {
        m_autoSwitchTimer->stop();
    }
    
    // Disconnect from VPN
    m_vpnManager->disconnectFromServer();
    
    // Update UI to reflect disconnected state
    updateUI();
    
    // Clear the status label
    ui->statusLabel->setText(tr("Disconnected"));
}

void MainWindow::onConnectClicked()
{
    QListWidgetItem *item = ui->serverList->currentItem();
    if (!item) {
        QMessageBox::warning(this, tr("Error"), tr("Please select a server first"));
        return;
    }
    
    QString serverPath = item->data(Qt::UserRole).toString();
    if (serverPath.isEmpty()) {
        QMessageBox::warning(this, tr("Error"), tr("Invalid server configuration"));
        return;
    }
    
    // Clear any previous output
    ui->outputText->clear();
    
    // Check if we have saved credentials
    if (!m_vpnManager->hasCredentials()) {
        // Show credential dialog
        bool ok;
        QString username = QInputDialog::getText(this, tr("VPN Authentication"),
                                               tr("Username:"), QLineEdit::Normal,
                                               QString(), &ok);
        if (!ok) return; // User cancelled
        
        QString password = QInputDialog::getText(this, tr("VPN Authentication"),
                                               tr("Password:"), QLineEdit::Password,
                                               QString(), &ok);
        if (!ok) return; // User cancelled
        
        // Save credentials
        m_vpnManager->setCredentials(username, password);
    }
    
    // Start connection
    m_vpnManager->connectToServer(serverPath);
    
    // Update UI - this will be further updated by the state change signal
    updateUI();
}

void MainWindow::onConnectFastestClicked()
{
    if (ui->protocolCombo->currentIndex() < 0) {
        QMessageBox::warning(this, tr("Error"), tr("Please select a protocol first"));
        return;
    }
    
    QString protocol = ui->protocolCombo->currentText();
    m_vpnManager->findFastestServer(protocol);
}

void MainWindow::onVpnStateChanged(VPNManager::ConnectionState state)
{
    switch (state) {
    case VPNManager::ConnectionState::Disconnected:
        ui->statusLabel->setText(tr("Disconnected"));
        ui->connectButton->setEnabled(true);
        ui->fastestButton->setEnabled(true);
        ui->disconnectButton->setEnabled(false);
        ui->protocolCombo->setEnabled(true);
        ui->serverList->setEnabled(true);
        break;
        
    case VPNManager::ConnectionState::Connecting:
        ui->statusLabel->setText(tr("Connecting..."));
        ui->connectButton->setEnabled(false);
        ui->fastestButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->protocolCombo->setEnabled(false);
        ui->serverList->setEnabled(false);
        break;
        
    case VPNManager::ConnectionState::Connected:
        ui->statusLabel->setText(tr("Connected"));
        ui->connectButton->setEnabled(false);
        ui->fastestButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->protocolCombo->setEnabled(false);
        ui->serverList->setEnabled(false);
        
        // Start auto-switch timer if enabled
        if (ui->autoSwitchCheck->isChecked()) {
            updateAutoSwitchTimer();
        }
        break;
        
    case VPNManager::ConnectionState::Disconnecting:
        ui->statusLabel->setText(tr("Disconnecting..."));
        ui->connectButton->setEnabled(false);
        ui->fastestButton->setEnabled(false);
        ui->disconnectButton->setEnabled(false);
        break;
        
    case VPNManager::ConnectionState::Error:
        ui->statusLabel->setText(tr("Connection error"));
        ui->connectButton->setEnabled(true);
        ui->fastestButton->setEnabled(true);
        ui->disconnectButton->setEnabled(false);
        ui->protocolCombo->setEnabled(true);
        ui->serverList->setEnabled(true);
        break;
    }
}

void MainWindow::onVpnOutput(const QString &output)
{
    ui->outputText->append(output);
    // Auto-scroll to bottom
    QScrollBar *sb = ui->outputText->verticalScrollBar();
    sb->setValue(sb->maximum());
}

void MainWindow::onClearCredentialsClicked()
{
    m_vpnManager->clearCredentials();
    QMessageBox::information(this, tr("Success"), tr("Saved credentials have been cleared."));
}

void MainWindow::onAutoSwitchToggled(bool checked)
{
    QSettings settings;
    settings.setValue("autoSwitchEnabled", checked);
    
    if (checked && m_vpnManager->connectionState() == VPNManager::ConnectionState::Connected) {
        updateAutoSwitchTimer();
    } else {
        m_autoSwitchTimer->stop();
    }
}

void MainWindow::onServerSelected(QListWidgetItem *item)
{
    if (!item) return;
    
    // Update the connect button state based on selection
    bool hasSelection = item && !item->data(Qt::UserRole).isNull();
    ui->connectButton->setEnabled(hasSelection);
}

void MainWindow::onVpnError(const QString &error)
{
    ui->outputText->append("\n[ERROR] " + error + "\n");
    QMessageBox::critical(this, tr("Error"), error);
    
    // Auto-scroll to bottom
    QScrollBar *sb = ui->outputText->verticalScrollBar();
    sb->setValue(sb->maximum());
}

void MainWindow::onFastestServerFound(const QString &serverPath, int pingTime)
{
    QFileInfo serverInfo(serverPath);
    QString serverName = serverInfo.fileName();
    
    qDebug() << "Looking for server:" << serverName << "in server list";
    
    // Find and select the fastest server in the list
    for (int i = 0; i < ui->serverList->count(); ++i) {
        QListWidgetItem *item = ui->serverList->item(i);
        QString itemPath = item->data(Qt::UserRole).toString();
        QFileInfo itemInfo(itemPath);
        
        qDebug() << "Checking item:" << itemInfo.fileName();
        
        // Compare just the filenames to avoid path mismatches
        if (itemInfo.fileName() == serverName) {
            qDebug() << "Found matching server at index" << i;
            ui->serverList->setCurrentItem(item);
            
            // Only connect if we're not already connected to this server
            if (m_vpnManager->currentServer() != itemPath) {
                m_vpnManager->connectToServer(itemPath);
            } else {
                qDebug() << "Already connected to this server";
            }
            return;
        }
    }
    
    qWarning() << "Server not found in list:" << serverName;
    QMessageBox::warning(this, 
                        tr("Server Not Found"), 
                        tr("The fastest server '%1' was not found in the server list.").arg(serverName));
}

void MainWindow::onPingTestProgress(int current, int total)
{
    ui->statusLabel->setText(tr("Testing servers: %1/%2").arg(current).arg(total));
}

void MainWindow::updateAutoSwitchTimer()
{
    if (!ui->autoSwitchCheck->isChecked() || !m_vpnManager->isConnected()) {
        return;
    }
    
    // Schedule next switch between 15 and 59 minutes from now
    int minutes = 15 + QRandomGenerator::global()->bounded(45);
    m_autoSwitchTimer->start(minutes * 60 * 1000);
    
    QString nextSwitch = QDateTime::currentDateTime().addSecs(minutes * 60).toString("hh:mm:ss");
    ui->statusLabel->setText(tr("Auto-switch at %1").arg(nextSwitch));
    
    // When timer times out, find and connect to the next best server
    if (m_autoSwitchTimer->isActive()) {
        connect(m_autoSwitchTimer, &QTimer::timeout, this, [this]() {
            if (ui->protocolCombo->currentIndex() >= 0) {
                QString protocol = ui->protocolCombo->currentText();
                m_vpnManager->testAllServers(protocol);
            }
        });
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // Save settings first
    saveSettings();
    
    // Stop any ongoing operations
    if (m_autoSwitchTimer && m_autoSwitchTimer->isActive()) {
        m_autoSwitchTimer->stop();
    }
    
    // Disconnect from VPN if connected
    if (m_vpnManager) {
        // Disconnect all signals to prevent callbacks during shutdown
        m_vpnManager->disconnect();
        
        // Disconnect from the server
        if (m_vpnManager->connectionState() == VPNManager::ConnectionState::Connected ||
            m_vpnManager->connectionState() == VPNManager::ConnectionState::Connecting) {
            m_vpnManager->disconnectFromServer();
            
            // Give it a moment to clean up (non-blocking)
            QTimer::singleShot(500, [this, event]() {
                // Force quit after a short delay
                QApplication::quit();
            });
            
            // Don't accept the event yet, we'll let the timer handle it
            event->ignore();
            return;
        }
    }
    
    // If we get here, we can close immediately
    event->accept();
    QApplication::quit();
}

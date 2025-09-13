#ifndef VPNMANAGER_H
#define VPNMANAGER_H

#include <QObject>
#include <QProcess>
#include <QTimer>
#include <QMap>
#include <QStringList>

class VPNManager : public QObject
{
    Q_OBJECT

public:
    enum class ConnectionState {
        Disconnected,
        Connecting,
        Connected,
        Disconnecting,
        Error
    };
    Q_ENUM(ConnectionState)

    explicit VPNManager(QObject *parent = nullptr);
    ~VPNManager();

    bool isConnected() const;
    ConnectionState connectionState() const;
    QString currentServer() const;
    QString currentProtocol() const;

    void setCredentials(const QString &username, const QString &password, const QString &sudoPassword = QString());
    void clearCredentials();
    bool hasCredentials() const;

    void connectToServer(const QString &configPath);
    void disconnectFromServer();
    
    void findFastestServer(const QString &protocol, int testCount = 20);
    void testAllServers(const QString &protocol);

    // Directory and protocol handling methods
    QString getVpnBaseDir() const { return "/usr/lib/vpnman"; }
    QStringList getAvailableProtocols() const;
    QString getProtocolDirName(const QString &displayName) const;
    QString getConfigDir() const;
    QString getCredentialFile() const;

signals:
    void connectionStateChanged(ConnectionState state);
    void outputReceived(const QString &output);
    void errorOccurred(const QString &error);
    void credentialsRequested();
    void fastestServerFound(const QString &serverPath, int pingTime);
    void pingTestStarted(int total);
    void pingTestProgress(int current, int total);
    void pingTestFinished(const QMap<QString, int> &results);

private slots:
    void onProcessStarted();
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);
    void onReadyReadStandardOutput();
    void onReadyReadStandardError();
    void onPingFinished(QProcess *process, int exitCode, QProcess::ExitStatus exitStatus);
    void onPingTimeout();
    void startNextPingBatch();
    void processPingFinished(const QString &serverPath, int exitCode);
    void processPingOutput(const QString &serverPath, const QString &output);
    void processAllPingsComplete();
    void cleanupPingTest();
    QString getHostnameFromConfig(const QString &serverPath);

private:
    struct PingResult {
        QString server;
        int pingTime; // in ms
        bool operator<(const PingResult &other) const {
            return pingTime < other.pingTime;
        }
    };

    QProcess *m_process;
    static const int MAX_PARALLEL_PINGS = 4;  // Number of parallel ping tests
    QList<QProcess*> m_pingProcesses;
    QTimer *m_pingTimer;
    QMap<QProcess*, QString> m_pingProcessMap;  // Map ping processes to server paths
    ConnectionState m_state;
    QString m_currentServer;  // Track current server path
    QString m_currentProtocol;
    QString m_username;
    QString m_password;
    QString m_sudoPassword;
    QList<QString> m_serversToTest;
    QMap<QString, int> m_pingResults;  // Map of server path to ping time
    int m_currentPingTest;
    int m_totalPingTests;
    bool m_testingAllServers;
    bool m_testInProgress; // Tracks if a ping test is currently in progress

    void setConnectionState(ConnectionState state);
    void startPingTest(const QString &serverPath);
    void saveCredentials();
    void loadCredentials();
};

#endif // VPNMANAGER_H

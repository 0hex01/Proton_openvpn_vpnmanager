#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QProcess>
#include <QListWidgetItem>
#include <QCloseEvent>
#include "vpnmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onProtocolChanged(int index);
    void onConnectClicked();
    void onDisconnectClicked();
    void onConnectFastestClicked();
    void onClearCredentialsClicked();
    void onAutoSwitchToggled(bool checked);
    void onServerSelected(QListWidgetItem *item);
    
    void onVpnStateChanged(VPNManager::ConnectionState state);
    void onVpnOutput(const QString &output);
    void onVpnError(const QString &error);
    void onFastestServerFound(const QString &serverPath, int pingTime);
    void onPingTestProgress(int current, int total);
    
    void updateAutoSwitchTimer();
    
private:
    Ui::MainWindow *ui;
    VPNManager *m_vpnManager;
    QTimer *m_autoSwitchTimer;
    QList<QString> m_recentServers;
    
    void setupConnections();
    void updateUI();
    void loadServerList();
    void saveSettings();
    void loadSettings();
    
protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // MAINWINDOW_H

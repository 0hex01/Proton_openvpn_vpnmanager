#ifndef VPNSERVER_H
#define VPNSERVER_H

#include <QString>
#include <QMetaType>

class VPNServer
{
public:
    VPNServer();
    VPNServer(const QString &name, const QString &path, const QString &protocol);
    
    bool isValid() const;
    QString displayName() const;
    QString configPath() const;
    QString protocol() const;
    int pingTime() const;
    void setPingTime(int ms);
    
    bool operator==(const VPNServer &other) const;
    bool operator<(const VPNServer &other) const;
    
private:
    QString m_name;
    QString m_path;
    QString m_protocol;
    int m_pingTime; // in ms
};

Q_DECLARE_METATYPE(VPNServer)

#endif // VPNSERVER_H

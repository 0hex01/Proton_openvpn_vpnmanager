#ifndef CREDENTIALMANAGER_H
#define CREDENTIALMANAGER_H

#include <QObject>
#include <QString>
#include <QByteArray>

class CredentialManager : public QObject
{
    Q_OBJECT

public:
    explicit CredentialManager(QObject *parent = nullptr);
    
    bool saveCredentials(const QString &service, const QString &username, const QString &password);
    bool getCredentials(const QString &service, QString &username, QString &password);
    bool deleteCredentials(const QString &service);
    
    static CredentialManager* instance();
    
private:
    static CredentialManager *m_instance;
    
    QByteArray generateKey() const;
    QByteArray encrypt(const QByteArray &data, const QByteArray &key) const;
    QByteArray decrypt(const QByteArray &data, const QByteArray &key) const;
    
    QString getCredentialFilePath() const;
    bool ensureCredentialDirExists() const;
};

#endif // CREDENTIALMANAGER_H

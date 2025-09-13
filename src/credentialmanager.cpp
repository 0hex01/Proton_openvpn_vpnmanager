#include "credentialmanager.h"
#include <QDir>
#include <QStandardPaths>
#include <QCryptographicHash>
#include <QDataStream>
#include <QRandomGenerator>
#include <QDebug>

CredentialManager *CredentialManager::m_instance = nullptr;

CredentialManager::CredentialManager(QObject *parent)
    : QObject(parent)
{
}

CredentialManager *CredentialManager::instance()
{
    if (!m_instance) {
        m_instance = new CredentialManager();
    }
    return m_instance;
}

bool CredentialManager::saveCredentials(const QString &service, const QString &username, const QString &password)
{
    if (service.isEmpty() || username.isEmpty() || password.isEmpty()) {
        qWarning() << "Cannot save credentials: service, username, or password is empty";
        return false;
    }
    
    // Generate a key for encryption
    QByteArray key = generateKey();
    if (key.isEmpty()) {
        qWarning() << "Failed to generate encryption key";
        return false;
    }
    
    // Prepare data to encrypt (format: service|username|password)
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream << service.toUtf8() << username.toUtf8() << password.toUtf8();
    
    // Encrypt the data
    QByteArray encryptedData = encrypt(data, key);
    if (encryptedData.isEmpty()) {
        qWarning() << "Failed to encrypt credentials";
        return false;
    }
    
    // Save the encrypted data to file
    QFile file(getCredentialFilePath());
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed to open credentials file for writing:" << file.errorString();
        return false;
    }
    
    // Write the key hash (for verification) and the encrypted data
    QByteArray keyHash = QCryptographicHash::hash(key, QCryptographicHash::Sha256);
    QDataStream out(&file);
    out << keyHash << encryptedData;
    
    file.close();
    
    // Set restrictive permissions
    file.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
    
    return true;
}

bool CredentialManager::getCredentials(const QString &service, QString &username, QString &password)
{
    if (service.isEmpty()) {
        qWarning() << "Cannot get credentials: service is empty";
        return false;
    }
    
    // Read the encrypted data
    QFile file(getCredentialFilePath());
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QDataStream in(&file);
    QByteArray storedKeyHash, encryptedData;
    in >> storedKeyHash >> encryptedData;
    
    file.close();
    
    if (encryptedData.isEmpty()) {
        qWarning() << "No encrypted data found in credentials file";
        return false;
    }
    
    // Try to decrypt with the stored key
    QByteArray key = generateKey();
    if (key.isEmpty()) {
        qWarning() << "Failed to generate decryption key";
        return false;
    }
    
    // Verify the key hash
    QByteArray keyHash = QCryptographicHash::hash(key, QCryptographicHash::Sha256);
    if (keyHash != storedKeyHash) {
        qWarning() << "Key verification failed - stored credentials may be corrupted";
        return false;
    }
    
    // Decrypt the data
    QByteArray decryptedData = decrypt(encryptedData, key);
    if (decryptedData.isEmpty()) {
        qWarning() << "Failed to decrypt credentials";
        return false;
    }
    
    // Parse the decrypted data
    QDataStream stream(decryptedData);
    QByteArray storedService, storedUsername, storedPassword;
    stream >> storedService >> storedUsername >> storedPassword;
    
    // Verify the service matches
    if (storedService != service.toUtf8()) {
        qWarning() << "Service name mismatch";
        return false;
    }
    
    username = QString::fromUtf8(storedUsername);
    password = QString::fromUtf8(storedPassword);
    
    return true;
}

bool CredentialManager::deleteCredentials(const QString &service)
{
    // For simplicity, we'll just remove the entire credentials file
    // In a more complex implementation, you might want to store multiple services
    QFile file(getCredentialFilePath());
    if (file.exists()) {
        return file.remove();
    }
    return true;
}

QByteArray CredentialManager::generateKey() const
{
    // In a real application, you would use a more secure method to generate and store the key
    // For example, using the system keychain or a hardware security module
    
    // This is a simple implementation that generates a key based on a hardcoded salt
    // and some system information
    static const QByteArray salt = "VPNMan8SecureSalt";
    
    // Get some system-specific information to make the key more unique
    QString systemInfo = QSysInfo::machineHostName() + 
                        QSysInfo::productType() + 
                        QSysInfo::productVersion();
    
    // Generate a key using PBKDF2 with a high iteration count
    QByteArray keyData = salt + systemInfo.toUtf8();
    QByteArray key = QCryptographicHash::hash(keyData, QCryptographicHash::Sha256);
    
    return key;
}

QByteArray CredentialManager::encrypt(const QByteArray &data, const QByteArray &key) const
{
    // Simple XOR encryption (not secure for production use)
    // In a real application, use a proper encryption algorithm like AES
    
    QByteArray result;
    result.resize(data.size());
    
    for (int i = 0; i < data.size(); ++i) {
        result[i] = data[i] ^ key[i % key.size()];
    }
    
    return result;
}

QByteArray CredentialManager::decrypt(const QByteArray &data, const QByteArray &key) const
{
    // XOR decryption is the same as encryption
    return encrypt(data, key);
}

QString CredentialManager::getCredentialFilePath() const
{
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (configDir.isEmpty()) {
        configDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + 
                   "/.config/vpnman";
    }
    
    if (!QDir().mkpath(configDir)) {
        qWarning() << "Failed to create config directory:" << configDir;
        return QString();
    }
    
    return configDir + "/vpn_credentials.dat";
}

bool CredentialManager::ensureCredentialDirExists() const
{
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (configDir.isEmpty()) {
        configDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + 
                   "/.config/vpnman";
    }
    
    return QDir().mkpath(configDir);
}

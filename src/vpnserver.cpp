#include "vpnserver.h"
#include <QFileInfo>

VPNServer::VPNServer()
    : m_pingTime(-1)
{
}

VPNServer::VPNServer(const QString &name, const QString &path, const QString &protocol)
    : m_name(name)
    , m_path(path)
    , m_protocol(protocol)
    , m_pingTime(-1)
{
}

bool VPNServer::isValid() const
{
    return !m_name.isEmpty() && !m_path.isEmpty() && QFileInfo::exists(m_path);
}

QString VPNServer::displayName() const
{
    return m_name;
}

QString VPNServer::configPath() const
{
    return m_path;
}

QString VPNServer::protocol() const
{
    return m_protocol;
}

int VPNServer::pingTime() const
{
    return m_pingTime;
}

void VPNServer::setPingTime(int ms)
{
    m_pingTime = ms;
}

bool VPNServer::operator==(const VPNServer &other) const
{
    return m_path == other.m_path;
}

bool VPNServer::operator<(const VPNServer &other) const
{
    // Sort by ping time, then by name
    if (m_pingTime >= 0 && other.m_pingTime >= 0) {
        return m_pingTime < other.m_pingTime;
    } else if (m_pingTime >= 0) {
        return true; // Servers with ping times come first
    } else if (other.m_pingTime >= 0) {
        return false;
    } else {
        return m_name < other.m_name;
    }
}

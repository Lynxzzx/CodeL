#include "core/SettingsManager.h"

#include "core/AppInfo.h"

SettingsManager::SettingsManager(QObject* parent)
    : QObject(parent)
    , m_settings(QString::fromLatin1(AppInfo::Organization),
                 QString::fromLatin1(AppInfo::Name))
{
}

int SettingsManager::fontSize() const
{
    return m_settings.value(QStringLiteral("editor/fontSize"), AppInfo::DefaultFontSize).toInt();
}

void SettingsManager::setFontSize(int size)
{
    m_settings.setValue(QStringLiteral("editor/fontSize"), size);
}

QString SettingsManager::themeId() const
{
    return m_settings.value(QStringLiteral("ui/theme"), QStringLiteral("dark")).toString();
}

void SettingsManager::setThemeId(const QString& themeId)
{
    m_settings.setValue(QStringLiteral("ui/theme"), themeId);
}

QString SettingsManager::lastFolder() const
{
    return m_settings.value(QStringLiteral("session/lastFolder")).toString();
}

void SettingsManager::setLastFolder(const QString& path)
{
    m_settings.setValue(QStringLiteral("session/lastFolder"), path);
}

QStringList SettingsManager::recentFiles() const
{
    return m_settings.value(QStringLiteral("session/recentFiles")).toStringList();
}

void SettingsManager::setRecentFiles(const QStringList& files)
{
    m_settings.setValue(QStringLiteral("session/recentFiles"), files);
}

bool SettingsManager::wordWrap() const
{
    return m_settings.value(QStringLiteral("editor/wordWrap"), false).toBool();
}

void SettingsManager::setWordWrap(bool enabled)
{
    m_settings.setValue(QStringLiteral("editor/wordWrap"), enabled);
}

int SettingsManager::tabWidth() const
{
    return m_settings.value(QStringLiteral("editor/tabWidth"), AppInfo::DefaultTabWidth).toInt();
}

void SettingsManager::setTabWidth(int width)
{
    m_settings.setValue(QStringLiteral("editor/tabWidth"), width);
}

bool SettingsManager::explorerVisible() const
{
    return m_settings.value(QStringLiteral("ui/explorerVisible"), true).toBool();
}

void SettingsManager::setExplorerVisible(bool visible)
{
    m_settings.setValue(QStringLiteral("ui/explorerVisible"), visible);
}

QByteArray SettingsManager::windowGeometry() const
{
    return m_settings.value(QStringLiteral("window/geometry")).toByteArray();
}

void SettingsManager::setWindowGeometry(const QByteArray& geometry)
{
    m_settings.setValue(QStringLiteral("window/geometry"), geometry);
}

QByteArray SettingsManager::splitterState() const
{
    return m_settings.value(QStringLiteral("window/splitter")).toByteArray();
}

void SettingsManager::setSplitterState(const QByteArray& state)
{
    m_settings.setValue(QStringLiteral("window/splitter"), state);
}

void SettingsManager::sync()
{
    m_settings.sync();
}

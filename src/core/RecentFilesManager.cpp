#include "core/RecentFilesManager.h"

#include "core/AppInfo.h"
#include "core/SettingsManager.h"

#include <QFileInfo>

RecentFilesManager::RecentFilesManager(SettingsManager& settings, QObject* parent)
    : QObject(parent)
    , m_settings(settings)
    , m_files(settings.recentFiles())
{
    pruneMissing();
}

QStringList RecentFilesManager::files() const
{
    return m_files;
}

void RecentFilesManager::add(const QString& path)
{
    const QFileInfo info(path);
    if (!info.exists() || !info.isFile()) {
        return;
    }

    const QString canonical = info.canonicalFilePath();
    m_files.removeAll(canonical);
    m_files.prepend(canonical);

    while (m_files.size() > AppInfo::RecentFilesLimit) {
        m_files.removeLast();
    }

    persist();
}

void RecentFilesManager::remove(const QString& path)
{
    const QFileInfo info(path);
    const QString canonical = info.exists() ? info.canonicalFilePath() : QFileInfo(path).absoluteFilePath();
    if (m_files.removeAll(canonical) > 0 || m_files.removeAll(path) > 0) {
        persist();
    }
}

void RecentFilesManager::pruneMissing()
{
    QStringList kept;
    kept.reserve(m_files.size());
    for (const QString& path : m_files) {
        if (QFileInfo::exists(path)) {
            kept.append(QFileInfo(path).canonicalFilePath());
        }
    }
    kept.removeDuplicates();
    if (kept != m_files) {
        m_files = kept;
        persist();
    }
}

void RecentFilesManager::persist()
{
    m_settings.setRecentFiles(m_files);
    Q_EMIT changed(m_files);
}

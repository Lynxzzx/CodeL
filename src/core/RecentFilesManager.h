#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class SettingsManager;

class RecentFilesManager : public QObject {
    Q_OBJECT

public:
    explicit RecentFilesManager(SettingsManager& settings, QObject* parent = nullptr);

    QStringList files() const;
    void add(const QString& path);
    void remove(const QString& path);
    void pruneMissing();

Q_SIGNALS:
    void changed(const QStringList& files);

private:
    void persist();

    SettingsManager& m_settings;
    QStringList m_files;
};

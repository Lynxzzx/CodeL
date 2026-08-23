#pragma once

#include <QByteArray>
#include <QObject>
#include <QSettings>
#include <QString>
#include <QStringList>

class SettingsManager : public QObject {
    Q_OBJECT

public:
    explicit SettingsManager(QObject* parent = nullptr);

    int fontSize() const;
    void setFontSize(int size);

    QString themeId() const;
    void setThemeId(const QString& themeId);

    QString lastFolder() const;
    void setLastFolder(const QString& path);

    QStringList recentFiles() const;
    void setRecentFiles(const QStringList& files);

    bool wordWrap() const;
    void setWordWrap(bool enabled);

    int tabWidth() const;
    void setTabWidth(int width);

    bool explorerVisible() const;
    void setExplorerVisible(bool visible);

    QByteArray windowGeometry() const;
    void setWindowGeometry(const QByteArray& geometry);

    QByteArray splitterState() const;
    void setSplitterState(const QByteArray& state);

    void sync();

private:
    mutable QSettings m_settings;
};

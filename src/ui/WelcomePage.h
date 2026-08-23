#pragma once

#include <QStringList>
#include <QWidget>

class QListWidget;

class WelcomePage : public QWidget {
    Q_OBJECT

public:
    explicit WelcomePage(QWidget* parent = nullptr);

    void setRecentFiles(const QStringList& files);

Q_SIGNALS:
    void openFileRequested();
    void openFolderRequested();
    void newFileRequested();
    void recentFileClicked(const QString& path);

private:
    QListWidget* m_recentList;
};

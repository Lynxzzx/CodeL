#pragma once

#include <QModelIndex>
#include <QWidget>

class QFileSystemModel;
class QTreeView;
class QLabel;
class QToolButton;
class QStackedWidget;

class FileExplorer : public QWidget {
    Q_OBJECT

public:
    explicit FileExplorer(QWidget* parent = nullptr);

    void openFolder(const QString& path);
    QString rootPath() const;
    void refresh();
    bool hasFolder() const;

Q_SIGNALS:
    void fileActivated(const QString& path);
    void folderOpened(const QString& path);
    void statusMessage(const QString& message);

public Q_SLOTS:
    void createFileHere();
    void createFolderHere();

private:
    QString selectedDirectory() const;
    QString selectedPath() const;
    void showContextMenu(const QPoint& pos);
    void renameSelected();
    void deleteSelected();
    void onActivated(const QModelIndex& index);
    void setEmptyState(bool empty);

    QFileSystemModel* m_model;
    QTreeView* m_tree;
    QStackedWidget* m_stack;
    QWidget* m_emptyPage;
    QLabel* m_title;
    QString m_rootPath;
};

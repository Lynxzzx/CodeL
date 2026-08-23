#include "filesystem/FileExplorer.h"

#include "filesystem/FileManager.h"
#include "utils/IconFactory.h"
#include "utils/PathUtils.h"

#include <QDir>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QStackedWidget>
#include <QToolButton>
#include <QTreeView>
#include <QVBoxLayout>

FileExplorer::FileExplorer(QWidget* parent)
    : QWidget(parent)
    , m_model(new QFileSystemModel(this))
    , m_tree(new QTreeView(this))
    , m_stack(new QStackedWidget(this))
    , m_emptyPage(new QWidget(this))
    , m_title(new QLabel(QStringLiteral("EXPLORER"), this))
{
    setObjectName(QStringLiteral("FileExplorer"));
    setMinimumWidth(180);

    m_model->setReadOnly(false);
    m_model->setFilter(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::AllDirs);
    m_model->setNameFilterDisables(false);

    m_tree->setModel(m_model);
    m_tree->setHeaderHidden(true);
    m_tree->setAnimated(true);
    m_tree->setIndentation(14);
    m_tree->setEditTriggers(QAbstractItemView::EditKeyPressed);
    m_tree->setContextMenuPolicy(Qt::CustomContextMenu);
    m_tree->setFrameShape(QFrame::NoFrame);
    m_tree->setFocusPolicy(Qt::StrongFocus);
    m_tree->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tree->setExpandsOnDoubleClick(true);
    for (int i = 1; i < m_model->columnCount(); ++i) {
        m_tree->hideColumn(i);
    }
    m_tree->header()->setStretchLastSection(true);

    m_title->setObjectName(QStringLiteral("ExplorerTitle"));
    QFont titleFont = m_title->font();
    titleFont.setPointSize(10);
    titleFont.setBold(true);
    titleFont.setLetterSpacing(QFont::AbsoluteSpacing, 0.8);
    m_title->setFont(titleFont);

    auto* refreshButton = new QToolButton(this);
    refreshButton->setIcon(IconFactory::icon(IconFactory::Kind::Refresh, 14));
    refreshButton->setToolTip(QStringLiteral("Refresh"));
    refreshButton->setAutoRaise(true);
    connect(refreshButton, &QToolButton::clicked, this, &FileExplorer::refresh);

    auto* header = new QWidget(this);
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(14, 10, 8, 6);
    headerLayout->addWidget(m_title);
    headerLayout->addStretch();
    headerLayout->addWidget(refreshButton);

    auto* emptyLabel = new QLabel(
        QStringLiteral("Open a folder to browse\nproject files."),
        m_emptyPage);
    emptyLabel->setAlignment(Qt::AlignCenter);
    emptyLabel->setWordWrap(true);
    auto* emptyLayout = new QVBoxLayout(m_emptyPage);
    emptyLayout->addStretch();
    emptyLayout->addWidget(emptyLabel);
    emptyLayout->addStretch();

    m_stack->addWidget(m_emptyPage);
    m_stack->addWidget(m_tree);
    setEmptyState(true);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(header);
    layout->addWidget(m_stack, 1);

    connect(m_tree, &QTreeView::activated, this, &FileExplorer::onActivated);
    connect(m_tree, &QTreeView::doubleClicked, this, &FileExplorer::onActivated);
    connect(m_tree, &QTreeView::customContextMenuRequested, this, &FileExplorer::showContextMenu);
}

void FileExplorer::openFolder(const QString& path)
{
    if (!PathUtils::isExistingDir(path)) {
        QMessageBox::warning(this, QStringLiteral("Open folder"),
                             QStringLiteral("Could not open folder.\nThe path does not exist or is not a directory."));
        return;
    }

    m_rootPath = QFileInfo(path).absoluteFilePath();
    const QModelIndex root = m_model->setRootPath(m_rootPath);
    m_tree->setRootIndex(root);
    m_title->setText(QFileInfo(m_rootPath).fileName().toUpper());
    setEmptyState(false);
    Q_EMIT folderOpened(m_rootPath);
}

QString FileExplorer::rootPath() const
{
    return m_rootPath;
}

void FileExplorer::refresh()
{
    if (m_rootPath.isEmpty()) {
        return;
    }
    const QString current = m_rootPath;
    m_model->setRootPath(QString());
    openFolder(current);
}

bool FileExplorer::hasFolder() const
{
    return !m_rootPath.isEmpty();
}

void FileExplorer::createFileHere()
{
    if (!hasFolder()) {
        QMessageBox::information(this, QStringLiteral("New file"),
                                 QStringLiteral("Open a folder before creating files."));
        return;
    }

    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("New file"),
                                               QStringLiteral("File name:"),
                                               QLineEdit::Normal, QStringLiteral("untitled.txt"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }

    const QString path = QDir(selectedDirectory()).filePath(name.trimmed());
    const FileManager::Result result = FileManager::createFile(path);
    if (!result.ok) {
        QMessageBox::critical(this, QStringLiteral("New file"), result.error);
        return;
    }
    refresh();
    Q_EMIT fileActivated(path);
}

void FileExplorer::createFolderHere()
{
    if (!hasFolder()) {
        QMessageBox::information(this, QStringLiteral("New folder"),
                                 QStringLiteral("Open a folder before creating folders."));
        return;
    }

    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("New folder"),
                                               QStringLiteral("Folder name:"),
                                               QLineEdit::Normal, QStringLiteral("New Folder"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }

    const QString path = QDir(selectedDirectory()).filePath(name.trimmed());
    const FileManager::Result result = FileManager::createFolder(path);
    if (!result.ok) {
        QMessageBox::critical(this, QStringLiteral("New folder"), result.error);
        return;
    }
    refresh();
}

QString FileExplorer::selectedDirectory() const
{
    const QString path = selectedPath();
    if (path.isEmpty()) {
        return m_rootPath;
    }
    const QFileInfo info(path);
    return info.isDir() ? info.absoluteFilePath() : info.absolutePath();
}

QString FileExplorer::selectedPath() const
{
    const QModelIndex index = m_tree->currentIndex();
    if (!index.isValid()) {
        return m_rootPath;
    }
    return m_model->filePath(index);
}

void FileExplorer::showContextMenu(const QPoint& pos)
{
    QMenu menu(this);
    menu.addAction(QStringLiteral("Open"), this, [this]() {
        onActivated(m_tree->currentIndex());
    });
    menu.addSeparator();
    menu.addAction(QStringLiteral("New File"), this, &FileExplorer::createFileHere);
    menu.addAction(QStringLiteral("New Folder"), this, &FileExplorer::createFolderHere);
    menu.addSeparator();
    menu.addAction(QStringLiteral("Rename"), this, &FileExplorer::renameSelected);
    menu.addAction(QStringLiteral("Delete"), this, &FileExplorer::deleteSelected);
    menu.addSeparator();
    menu.addAction(QStringLiteral("Refresh"), this, &FileExplorer::refresh);
    menu.exec(m_tree->viewport()->mapToGlobal(pos));
}

void FileExplorer::renameSelected()
{
    const QString from = selectedPath();
    if (from.isEmpty() || from == m_rootPath) {
        return;
    }

    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("Rename"),
                                               QStringLiteral("New name:"),
                                               QLineEdit::Normal,
                                               QFileInfo(from).fileName(), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }

    const QString to = QDir(QFileInfo(from).absolutePath()).filePath(name.trimmed());
    const FileManager::Result result = FileManager::renamePath(from, to);
    if (!result.ok) {
        QMessageBox::critical(this, QStringLiteral("Rename"), result.error);
        return;
    }
    refresh();
}

void FileExplorer::deleteSelected()
{
    const QString path = selectedPath();
    if (path.isEmpty() || path == m_rootPath) {
        return;
    }

    const QFileInfo info(path);
    const QString kind = info.isDir() ? QStringLiteral("folder") : QStringLiteral("file");
    const auto answer = QMessageBox::question(
        this,
        QStringLiteral("Delete"),
        QStringLiteral("Delete this %1?\n%2").arg(kind, PathUtils::nativePath(path)),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    const FileManager::Result result = FileManager::removePath(path);
    if (!result.ok) {
        QMessageBox::critical(this, QStringLiteral("Delete"), result.error);
        return;
    }
    refresh();
}

void FileExplorer::onActivated(const QModelIndex& index)
{
    if (!index.isValid()) {
        return;
    }
    const QString path = m_model->filePath(index);
    if (QFileInfo(path).isFile()) {
        Q_EMIT fileActivated(path);
    }
}

void FileExplorer::setEmptyState(bool empty)
{
    m_stack->setCurrentWidget(empty ? static_cast<QWidget*>(m_emptyPage) : static_cast<QWidget*>(m_tree));
}

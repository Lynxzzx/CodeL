#include "app/MainWindow.h"

#include "app/Application.h"
#include "core/AppInfo.h"
#include "editor/CodeEditor.h"
#include "editor/EditorTabManager.h"
#include "editor/EditorWidget.h"
#include "editor/Language.h"
#include "filesystem/FileExplorer.h"
#include "ui/AboutDialog.h"
#include "ui/EditorStatusBar.h"
#include "ui/FindReplaceBar.h"
#include "ui/WelcomePage.h"
#include "utils/IconFactory.h"
#include "utils/PathUtils.h"

#include <QAction>
#include <QCloseEvent>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStackedWidget>
#include <QToolBar>
#include <QVBoxLayout>

MainWindow::MainWindow(Application& app, QWidget* parent)
    : QMainWindow(parent)
    , m_app(app)
{
    setWindowTitle(QString::fromLatin1(AppInfo::Name));
    setMinimumSize(AppInfo::MinWindowWidth, AppInfo::MinWindowHeight);
    resize(AppInfo::DefaultWindowWidth, AppInfo::DefaultWindowHeight);
    setWindowIcon(IconFactory::appIcon());

    buildUi();
    buildMenus();
    buildToolbar();
    connectSignals();
    applyEditorSettings();
    restoreSession();
    updateActions();
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (!m_tabs->closeAll()) {
        event->ignore();
        return;
    }
    persistSession();
    event->accept();
}

void MainWindow::buildUi()
{
    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_splitter = new QSplitter(Qt::Horizontal, central);
    m_splitter->setChildrenCollapsible(false);
    m_splitter->setHandleWidth(1);

    m_explorer = new FileExplorer(m_splitter);

    auto* editorPane = new QWidget(m_splitter);
    auto* editorLayout = new QVBoxLayout(editorPane);
    editorLayout->setContentsMargins(0, 0, 0, 0);
    editorLayout->setSpacing(0);

    m_findBar = new FindReplaceBar(editorPane);

    m_stack = new QStackedWidget(editorPane);
    m_welcome = new WelcomePage(m_stack);
    m_tabs = new EditorTabManager(m_stack);
    m_stack->addWidget(m_welcome);
    m_stack->addWidget(m_tabs);

    editorLayout->addWidget(m_findBar);
    editorLayout->addWidget(m_stack, 1);

    m_splitter->addWidget(m_explorer);
    m_splitter->addWidget(editorPane);
    m_splitter->setStretchFactor(0, 0);
    m_splitter->setStretchFactor(1, 1);
    m_splitter->setSizes({AppInfo::DefaultSidebarWidth, AppInfo::DefaultWindowWidth - AppInfo::DefaultSidebarWidth});

    root->addWidget(m_splitter, 1);
    m_status = new EditorStatusBar(central);
    root->addWidget(m_status);

    setCentralWidget(central);
    showWelcome(true);
}

void MainWindow::buildMenus()
{
    QMenu* fileMenu = menuBar()->addMenu(QStringLiteral("&File"));
    fileMenu->addAction(QStringLiteral("&New File"), QKeySequence::New, this, &MainWindow::newFile);
    fileMenu->addAction(QStringLiteral("&Open File..."), QKeySequence::Open, this, &MainWindow::openFile);
    fileMenu->addAction(QStringLiteral("Open &Folder..."),
                        QKeySequence(QStringLiteral("Ctrl+Shift+O")),
                        this, &MainWindow::openFolder);
    fileMenu->addSeparator();
    m_saveAction = fileMenu->addAction(QStringLiteral("&Save"), QKeySequence::Save, this, &MainWindow::saveFile);
    m_saveAsAction = fileMenu->addAction(QStringLiteral("Save &As..."),
                                         QKeySequence(QStringLiteral("Ctrl+Shift+S")),
                                         this, &MainWindow::saveFileAs);
    m_closeAction = fileMenu->addAction(QStringLiteral("&Close"),
                                        QKeySequence(QStringLiteral("Ctrl+W")),
                                        this, &MainWindow::closeFile);
    fileMenu->addSeparator();
    fileMenu->addAction(QStringLiteral("E&xit"), QKeySequence::Quit, this, &MainWindow::close);

    QMenu* editMenu = menuBar()->addMenu(QStringLiteral("&Edit"));
    m_undoAction = editMenu->addAction(QStringLiteral("&Undo"), QKeySequence::Undo, this, &MainWindow::undo);
    m_redoAction = editMenu->addAction(QStringLiteral("&Redo"), QKeySequence::Redo, this, &MainWindow::redo);
    editMenu->addSeparator();
    m_cutAction = editMenu->addAction(QStringLiteral("Cu&t"), QKeySequence::Cut, this, &MainWindow::cut);
    m_copyAction = editMenu->addAction(QStringLiteral("&Copy"), QKeySequence::Copy, this, &MainWindow::copy);
    m_pasteAction = editMenu->addAction(QStringLiteral("&Paste"), QKeySequence::Paste, this, &MainWindow::paste);
    m_selectAllAction = editMenu->addAction(QStringLiteral("Select &All"), QKeySequence::SelectAll, this, &MainWindow::selectAll);
    editMenu->addSeparator();
    m_findAction = editMenu->addAction(QStringLiteral("&Find"), QKeySequence::Find, this, &MainWindow::showFind);
    m_replaceAction = editMenu->addAction(QStringLiteral("&Replace"), QKeySequence::Replace, this, &MainWindow::showReplace);

    QMenu* viewMenu = menuBar()->addMenu(QStringLiteral("&View"));
    m_toggleExplorerAction = viewMenu->addAction(QStringLiteral("Toggle &Explorer"),
                                                 QKeySequence(QStringLiteral("Ctrl+B")),
                                                 this, &MainWindow::toggleExplorer);
    m_toggleExplorerAction->setCheckable(true);
    m_toggleExplorerAction->setChecked(true);
    viewMenu->addSeparator();
    auto* zoomInAction = viewMenu->addAction(QStringLiteral("Zoom &In"), this, &MainWindow::zoomIn);
    zoomInAction->setShortcuts({QKeySequence::ZoomIn, QKeySequence(Qt::CTRL | Qt::Key_Equal)});
    viewMenu->addAction(QStringLiteral("Zoom &Out"), QKeySequence::ZoomOut, this, &MainWindow::zoomOut);
    viewMenu->addAction(QStringLiteral("&Reset Zoom"), QKeySequence(Qt::CTRL | Qt::Key_0), this, &MainWindow::resetZoom);
    viewMenu->addSeparator();
    viewMenu->addAction(QStringLiteral("Toggle &Fullscreen"), QKeySequence::FullScreen, this, &MainWindow::toggleFullscreen);

    QMenu* helpMenu = menuBar()->addMenu(QStringLiteral("&Help"));
    helpMenu->addAction(QStringLiteral("&About CodeL"), this, &MainWindow::showAbout);
}

void MainWindow::buildToolbar()
{
    auto* toolbar = addToolBar(QStringLiteral("Main"));
    toolbar->setMovable(false);
    toolbar->setIconSize(QSize(16, 16));
    toolbar->setToolButtonStyle(Qt::ToolButtonIconOnly);

    toolbar->addAction(IconFactory::icon(IconFactory::Kind::NewFile), QStringLiteral("New File"), this, &MainWindow::newFile);
    toolbar->addAction(IconFactory::icon(IconFactory::Kind::OpenFile), QStringLiteral("Open File"), this, &MainWindow::openFile);
    toolbar->addAction(IconFactory::icon(IconFactory::Kind::OpenFolder), QStringLiteral("Open Folder"), this, &MainWindow::openFolder);
    toolbar->addAction(IconFactory::icon(IconFactory::Kind::Save), QStringLiteral("Save"), this, &MainWindow::saveFile);
    toolbar->addSeparator();
    toolbar->addAction(IconFactory::icon(IconFactory::Kind::Search), QStringLiteral("Find"), this, &MainWindow::showFind);
    toolbar->addAction(IconFactory::icon(IconFactory::Kind::Explorer), QStringLiteral("Toggle Explorer"), this, &MainWindow::toggleExplorer);
}

void MainWindow::connectSignals()
{
    m_tabs->setSaveAsHandler([this](EditorWidget* editor) {
        return saveEditorAs(editor);
    });

    connect(m_welcome, &WelcomePage::openFileRequested, this, &MainWindow::openFile);
    connect(m_welcome, &WelcomePage::openFolderRequested, this, &MainWindow::openFolder);
    connect(m_welcome, &WelcomePage::newFileRequested, this, &MainWindow::newFile);
    connect(m_welcome, &WelcomePage::recentFileClicked, this, &MainWindow::openFilePath);

    connect(m_explorer, &FileExplorer::fileActivated, this, &MainWindow::openFilePath);
    connect(m_explorer, &FileExplorer::folderOpened, this, [this](const QString& path) {
        m_app.settings().setLastFolder(path);
    });

    connect(m_tabs, &EditorTabManager::editorActivated, this, [this](EditorWidget* editor) {
        updateActions();
        updateStatusFromEditor(editor);
        if (editor && m_findBar->isOpen()) {
            editor->editor()->setSearchTerm(m_findBar->findText(), m_findBar->caseSensitive());
            m_findBar->setMatchStatus(editor->editor()->currentSearchIndex(),
                                      editor->editor()->searchMatchCount());
        }
    });
    connect(m_tabs, &EditorTabManager::lastTabClosed, this, [this]() {
        showWelcome(true);
        m_findBar->closeBar();
        m_status->setIdle();
        updateActions();
    });
    connect(m_tabs, &EditorTabManager::modificationStatusChanged, this, &MainWindow::updateActions);

    connect(&m_app.recentFiles(), &RecentFilesManager::changed, m_welcome, &WelcomePage::setRecentFiles);

    connect(m_findBar, &FindReplaceBar::findRequested, this, [this](const QString& text, bool caseSensitive) {
        if (EditorWidget* editor = m_tabs->currentEditor()) {
            editor->editor()->setSearchTerm(text, caseSensitive);
            m_findBar->setMatchStatus(editor->editor()->currentSearchIndex(),
                                      editor->editor()->searchMatchCount());
        }
    });
    connect(m_findBar, &FindReplaceBar::findNextRequested, this, [this]() {
        if (EditorWidget* editor = m_tabs->currentEditor()) {
            editor->editor()->findNext();
            m_findBar->setMatchStatus(editor->editor()->currentSearchIndex(),
                                      editor->editor()->searchMatchCount());
        }
    });
    connect(m_findBar, &FindReplaceBar::findPreviousRequested, this, [this]() {
        if (EditorWidget* editor = m_tabs->currentEditor()) {
            editor->editor()->findPrevious();
            m_findBar->setMatchStatus(editor->editor()->currentSearchIndex(),
                                      editor->editor()->searchMatchCount());
        }
    });
    connect(m_findBar, &FindReplaceBar::replaceRequested, this, [this]() {
        if (EditorWidget* editor = m_tabs->currentEditor()) {
            editor->editor()->replaceCurrent(m_findBar->replaceText());
            m_findBar->setMatchStatus(editor->editor()->currentSearchIndex(),
                                      editor->editor()->searchMatchCount());
        }
    });
    connect(m_findBar, &FindReplaceBar::replaceAllRequested, this, [this]() {
        if (EditorWidget* editor = m_tabs->currentEditor()) {
            editor->editor()->replaceAll(m_findBar->replaceText());
            m_findBar->setMatchStatus(editor->editor()->currentSearchIndex(),
                                      editor->editor()->searchMatchCount());
        }
    });
    connect(m_findBar, &FindReplaceBar::closed, this, [this]() {
        if (EditorWidget* editor = m_tabs->currentEditor()) {
            editor->editor()->clearSearch();
            editor->editor()->setFocus();
        }
    });
}

void MainWindow::restoreSession()
{
    const QByteArray geometry = m_app.settings().windowGeometry();
    if (!geometry.isEmpty()) {
        restoreGeometry(geometry);
    }

    const QByteArray splitter = m_app.settings().splitterState();
    if (!splitter.isEmpty()) {
        m_splitter->restoreState(splitter);
    }

    const bool explorerVisible = m_app.settings().explorerVisible();
    m_explorer->setVisible(explorerVisible);
    m_toggleExplorerAction->setChecked(explorerVisible);

    const QString lastFolder = m_app.settings().lastFolder();
    if (PathUtils::isExistingDir(lastFolder)) {
        m_explorer->openFolder(lastFolder);
    }

    m_app.recentFiles().pruneMissing();
    m_welcome->setRecentFiles(m_app.recentFiles().files());
}

void MainWindow::persistSession()
{
    m_app.settings().setWindowGeometry(saveGeometry());
    m_app.settings().setSplitterState(m_splitter->saveState());
    m_app.settings().setExplorerVisible(m_explorer->isVisible());
    m_app.settings().setFontSize(m_app.settings().fontSize());
    if (m_explorer->hasFolder()) {
        m_app.settings().setLastFolder(m_explorer->rootPath());
    }
    m_app.settings().sync();
}

void MainWindow::updateActions()
{
    const bool hasEditor = m_tabs->hasEditors() && m_tabs->currentEditor() != nullptr;
    const QList<QAction*> editorActions = {
        m_saveAction, m_saveAsAction, m_closeAction,
        m_undoAction, m_redoAction, m_cutAction, m_copyAction,
        m_pasteAction, m_selectAllAction, m_findAction, m_replaceAction
    };
    for (QAction* action : editorActions) {
        if (action) {
            action->setEnabled(hasEditor);
        }
    }
}

void MainWindow::updateStatusFromEditor(EditorWidget* editor)
{
    if (!editor) {
        m_status->setIdle();
        return;
    }

    m_status->setCursorPosition(editor->editor()->currentLine(), editor->editor()->currentColumn());
    m_status->setTabWidth(m_app.settings().tabWidth());
    m_status->setEncoding(QStringLiteral("UTF-8"));
    m_status->setLanguage(languageDisplayName(editor->language()));

    for (int i = 0; i < m_tabs->count(); ++i) {
        if (EditorWidget* other = m_tabs->editorAt(i)) {
            disconnect(other, &EditorWidget::cursorPositionChanged, this, nullptr);
        }
    }
    connect(editor, &EditorWidget::cursorPositionChanged, this, [this](int line, int column) {
        m_status->setCursorPosition(line, column);
    });
}

void MainWindow::showWelcome(bool show)
{
    m_stack->setCurrentWidget(show ? static_cast<QWidget*>(m_welcome) : static_cast<QWidget*>(m_tabs));
}

void MainWindow::applyEditorSettings()
{
    m_tabs->applyTheme(m_app.theme().palette());
    m_tabs->setEditorFontSize(m_app.settings().fontSize());
    m_tabs->setTabWidth(m_app.settings().tabWidth());
    m_tabs->setWordWrapEnabled(m_app.settings().wordWrap());
    m_status->setTabWidth(m_app.settings().tabWidth());
}

void MainWindow::newFile()
{
    showWelcome(false);
    EditorWidget* editor = m_tabs->createUntitled();
    updateStatusFromEditor(editor);
    updateActions();
}

void MainWindow::openFile()
{
    const QString startDir = m_explorer->hasFolder()
        ? m_explorer->rootPath()
        : m_app.settings().lastFolder();
    const QString path = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Open File"),
        startDir,
        PathUtils::supportedOpenFilters().join(QStringLiteral(";;")));
    if (!path.isEmpty()) {
        openFilePath(path);
    }
}

void MainWindow::openFilePath(const QString& path)
{
    if (path.isEmpty()) {
        return;
    }

    if (!QFileInfo::exists(path)) {
        m_app.recentFiles().remove(path);
        m_welcome->setRecentFiles(m_app.recentFiles().files());
        QMessageBox::warning(this, QStringLiteral("Open file"),
                             QStringLiteral("Could not open file.\nThe file no longer exists:\n%1")
                                 .arg(PathUtils::nativePath(path)));
        return;
    }

    const qint64 size = QFileInfo(path).size();
    if (size > AppInfo::LargeFileWarnBytes) {
        const auto answer = QMessageBox::question(
            this,
            QStringLiteral("Large file"),
            QStringLiteral("This file is large (%1 MB). Opening it may be slower.\nContinue?")
                .arg(size / (1024.0 * 1024.0), 0, 'f', 1),
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::Yes);
        if (answer != QMessageBox::Yes) {
            return;
        }
    }

    QString error;
    EditorWidget* editor = m_tabs->openFile(path, &error);
    if (!editor) {
        QMessageBox::critical(this, QStringLiteral("Open file"), error);
        return;
    }

    showWelcome(false);
    m_app.recentFiles().add(path);
    m_welcome->setRecentFiles(m_app.recentFiles().files());
    updateStatusFromEditor(editor);
    updateActions();
}

void MainWindow::openFolder()
{
    const QString startDir = m_explorer->hasFolder()
        ? m_explorer->rootPath()
        : m_app.settings().lastFolder();
    const QString path = QFileDialog::getExistingDirectory(
        this,
        QStringLiteral("Open Folder"),
        startDir);
    if (path.isEmpty()) {
        return;
    }
    m_explorer->openFolder(path);
    if (!m_explorer->isVisible()) {
        m_explorer->setVisible(true);
        m_toggleExplorerAction->setChecked(true);
    }
}

void MainWindow::saveFile()
{
    EditorWidget* editor = m_tabs->currentEditor();
    if (!editor) {
        return;
    }
    if (editor->isUntitled()) {
        saveFileAs();
        return;
    }
    if (m_tabs->saveCurrent()) {
        m_app.recentFiles().add(editor->filePath());
        m_welcome->setRecentFiles(m_app.recentFiles().files());
        updateStatusFromEditor(editor);
    }
}

bool MainWindow::saveFileAs()
{
    return saveEditorAs(m_tabs->currentEditor());
}

bool MainWindow::saveEditorAs(EditorWidget* editor)
{
    if (!editor) {
        return false;
    }

    QString startPath = editor->filePath();
    if (startPath.isEmpty()) {
        startPath = m_explorer->hasFolder()
            ? QDir(m_explorer->rootPath()).filePath(QStringLiteral("untitled.txt"))
            : QStringLiteral("untitled.txt");
    }

    const QString path = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("Save As"),
        startPath,
        PathUtils::supportedOpenFilters().join(QStringLiteral(";;")));
    if (path.isEmpty()) {
        return false;
    }

    if (!editor->saveToPath(path)) {
        QMessageBox::critical(this, QStringLiteral("Save failed"), editor->lastError());
        return false;
    }
    const int index = m_tabs->indexOf(editor);
    if (index >= 0) {
        m_tabs->updateTabTitle(index);
    }
    m_app.recentFiles().add(path);
    m_welcome->setRecentFiles(m_app.recentFiles().files());
    updateStatusFromEditor(m_tabs->currentEditor());
    return true;
}

void MainWindow::closeFile()
{
    m_tabs->closeCurrent();
    updateActions();
}

void MainWindow::undo()
{
    if (EditorWidget* editor = m_tabs->currentEditor()) {
        editor->editor()->undo();
    }
}

void MainWindow::redo()
{
    if (EditorWidget* editor = m_tabs->currentEditor()) {
        editor->editor()->redo();
    }
}

void MainWindow::cut()
{
    if (EditorWidget* editor = m_tabs->currentEditor()) {
        editor->editor()->cut();
    }
}

void MainWindow::copy()
{
    if (EditorWidget* editor = m_tabs->currentEditor()) {
        editor->editor()->copy();
    }
}

void MainWindow::paste()
{
    if (EditorWidget* editor = m_tabs->currentEditor()) {
        editor->editor()->paste();
    }
}

void MainWindow::selectAll()
{
    if (EditorWidget* editor = m_tabs->currentEditor()) {
        editor->editor()->selectAll();
    }
}

void MainWindow::toggleExplorer()
{
    const bool visible = !m_explorer->isVisible();
    m_explorer->setVisible(visible);
    m_toggleExplorerAction->setChecked(visible);
}

void MainWindow::zoomIn()
{
    const int next = qMin(AppInfo::MaxFontSize, m_app.settings().fontSize() + 1);
    m_app.settings().setFontSize(next);
    m_tabs->setEditorFontSize(next);
}

void MainWindow::zoomOut()
{
    const int next = qMax(AppInfo::MinFontSize, m_app.settings().fontSize() - 1);
    m_app.settings().setFontSize(next);
    m_tabs->setEditorFontSize(next);
}

void MainWindow::resetZoom()
{
    m_app.settings().setFontSize(AppInfo::DefaultFontSize);
    m_tabs->setEditorFontSize(AppInfo::DefaultFontSize);
}

void MainWindow::toggleFullscreen()
{
    if (isFullScreen()) {
        showNormal();
    } else {
        showFullScreen();
    }
}

void MainWindow::showFind()
{
    if (!m_tabs->currentEditor()) {
        return;
    }
    m_findBar->openFind();
}

void MainWindow::showReplace()
{
    if (!m_tabs->currentEditor()) {
        return;
    }
    m_findBar->openReplace();
}

void MainWindow::showAbout()
{
    AboutDialog dialog(this);
    dialog.exec();
}

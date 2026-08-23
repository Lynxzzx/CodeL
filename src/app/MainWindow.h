#pragma once

#include "editor/EditorWidget.h"

#include <QMainWindow>

class Application;
class EditorTabManager;
class FileExplorer;
class WelcomePage;
class FindReplaceBar;
class EditorStatusBar;
class QSplitter;
class QStackedWidget;
class QAction;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(Application& app, QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void buildUi();
    void buildMenus();
    void buildToolbar();
    void connectSignals();
    void restoreSession();
    void persistSession();
    void updateActions();
    void updateStatusFromEditor(EditorWidget* editor);
    void showWelcome(bool show);
    void applyEditorSettings();

    void newFile();
    void openFile();
    void openFilePath(const QString& path);
    void openFolder();
    void saveFile();
    bool saveFileAs();
    bool saveEditorAs(EditorWidget* editor);
    void closeFile();
    void undo();
    void redo();
    void cut();
    void copy();
    void paste();
    void selectAll();
    void toggleExplorer();
    void zoomIn();
    void zoomOut();
    void resetZoom();
    void toggleFullscreen();
    void showFind();
    void showReplace();
    void showAbout();

    Application& m_app;
    FileExplorer* m_explorer = nullptr;
    EditorTabManager* m_tabs = nullptr;
    WelcomePage* m_welcome = nullptr;
    FindReplaceBar* m_findBar = nullptr;
    EditorStatusBar* m_status = nullptr;
    QSplitter* m_splitter = nullptr;
    QStackedWidget* m_stack = nullptr;

    QAction* m_saveAction = nullptr;
    QAction* m_saveAsAction = nullptr;
    QAction* m_closeAction = nullptr;
    QAction* m_undoAction = nullptr;
    QAction* m_redoAction = nullptr;
    QAction* m_cutAction = nullptr;
    QAction* m_copyAction = nullptr;
    QAction* m_pasteAction = nullptr;
    QAction* m_selectAllAction = nullptr;
    QAction* m_findAction = nullptr;
    QAction* m_replaceAction = nullptr;
    QAction* m_toggleExplorerAction = nullptr;
};

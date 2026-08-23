#pragma once

#include "core/ThemeManager.h"

#include <QTabWidget>
#include <functional>

class EditorWidget;
class QWidget;

class EditorTabManager : public QTabWidget {
    Q_OBJECT

public:
    explicit EditorTabManager(QWidget* parent = nullptr);

    EditorWidget* currentEditor() const;
    EditorWidget* editorAt(int index) const;
    int findTab(const QString& filePath) const;
    bool hasEditors() const;

    EditorWidget* createUntitled();
    EditorWidget* openFile(const QString& path, QString* error = nullptr);
    bool saveCurrent();
    bool saveCurrentAs(const QString& path);
    bool closeTab(int index);
    bool closeCurrent();
    bool closeAll();

    void setSaveAsHandler(const std::function<bool(EditorWidget*)>& handler);

    void applyTheme(const ThemePalette& palette);
    void setEditorFontSize(int pointSize);
    void setTabWidth(int spaces);
    void setWordWrapEnabled(bool enabled);
    void updateTabTitle(int index);

Q_SIGNALS:
    void editorActivated(EditorWidget* editor);
    void lastTabClosed();
    void modificationStatusChanged();

private:
    void attachEditor(EditorWidget* editor);
    QString nextUntitledName();
    int confirmClose(EditorWidget* editor);

    std::function<bool(EditorWidget*)> m_saveAsHandler;
    ThemePalette m_palette;
    int m_fontSize = 13;
    int m_tabWidth = 4;
    bool m_wordWrap = false;
    int m_untitledCounter = 0;
};

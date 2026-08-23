#pragma once

#include "core/ThemeManager.h"
#include "editor/Language.h"

#include <QString>
#include <QWidget>

class CodeEditor;
class SyntaxHighlighter;

class EditorWidget : public QWidget {
    Q_OBJECT

public:
    explicit EditorWidget(QWidget* parent = nullptr);

    CodeEditor* editor() const;
    QString filePath() const;
    void setFilePath(const QString& path);
    bool isUntitled() const;
    bool isModified() const;
    void setModified(bool modified);
    Language language() const;
    QString displayName() const;
    QString tabTitle() const;

    bool loadFromDisk();
    bool saveToDisk();
    bool saveToPath(const QString& path);
    QString lastError() const;

    void applyTheme(const ThemePalette& palette);
    void setEditorFontSize(int pointSize);
    void setTabWidth(int spaces);
    void setWordWrapEnabled(bool enabled);

Q_SIGNALS:
    void modificationChanged(bool modified);
    void cursorPositionChanged(int line, int column);
    void filePathChanged(const QString& path);

private:
    void refreshLanguage();

    CodeEditor* m_editor;
    SyntaxHighlighter* m_highlighter;
    QString m_filePath;
    QString m_lastError;
    Language m_language = Language::PlainText;
    bool m_untitled = true;
};

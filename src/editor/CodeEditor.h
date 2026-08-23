#pragma once

#include "core/ThemeManager.h"

#include <QPlainTextEdit>
#include <QString>
#include <QVector>

class LineNumberArea;
class QPaintEvent;
class QResizeEvent;
class QKeyEvent;
class QWheelEvent;

class CodeEditor : public QPlainTextEdit {
    Q_OBJECT

public:
    explicit CodeEditor(QWidget* parent = nullptr);

    void applyTheme(const ThemePalette& palette);
    void setTabWidth(int spaces);
    int tabWidth() const;
    void setEditorFontSize(int pointSize);
    int editorFontSize() const;
    void setWordWrapEnabled(bool enabled);

    int lineNumberAreaWidth() const;
    void paintLineNumberArea(QPaintEvent* event);

    void indentSelection();
    void unindentSelection();

    void setSearchTerm(const QString& term, bool caseSensitive);
    void findNext();
    void findPrevious();
    bool replaceCurrent(const QString& replacement);
    int replaceAll(const QString& replacement);
    int searchMatchCount() const;
    int currentSearchIndex() const;
    void clearSearch();

    int currentLine() const;
    int currentColumn() const;

Q_SIGNALS:
    void cursorLocationChanged(int line, int column);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void changeEvent(QEvent* event) override;

private:
    void updateLineNumberAreaWidth();
    void updateLineNumberArea(const QRect& rect, int dy);
    void highlightCurrentDecorations();
    void handleNewLine();
    QString indentOfLine(const QString& line) const;
    QString spacesForTab() const;
    void applyIndentToLines(bool add);
    void collectSearchMatches();
    void selectSearchMatch(int index);
    void rebuildEditorFont();

    LineNumberArea* m_lineNumberArea;
    ThemePalette m_palette;
    int m_tabWidth = 4;
    int m_fontSize = 13;
    QString m_searchTerm;
    bool m_searchCaseSensitive = false;
    QVector<int> m_searchPositions;
    int m_searchIndex = -1;
};

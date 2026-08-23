#include "editor/CodeEditor.h"

#include "core/AppInfo.h"
#include "editor/LineNumberArea.h"

#include <QFontDatabase>
#include <QKeyEvent>
#include <QPainter>
#include <QScrollBar>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QWheelEvent>

namespace {

QFont editorFont(int pointSize)
{
    QStringList families;
    families << QStringLiteral("Cascadia Code")
             << QStringLiteral("Cascadia Mono")
             << QStringLiteral("JetBrains Mono")
             << QStringLiteral("Consolas")
             << QStringLiteral("Source Code Pro")
             << QStringLiteral("Menlo")
             << QStringLiteral("DejaVu Sans Mono");

    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    for (const QString& family : families) {
        QFont candidate(family);
        if (QFontInfo(candidate).family().compare(family, Qt::CaseInsensitive) == 0) {
            font = candidate;
            break;
        }
    }
    font.setStyleHint(QFont::Monospace);
    font.setFixedPitch(true);
    font.setPointSize(qBound(AppInfo::MinFontSize, pointSize, AppInfo::MaxFontSize));
    return font;
}

int leadingSpaces(const QString& line)
{
    int count = 0;
    while (count < line.size() && line.at(count) == QLatin1Char(' ')) {
        ++count;
    }
    return count;
}

} // namespace

CodeEditor::CodeEditor(QWidget* parent)
    : QPlainTextEdit(parent)
    , m_lineNumberArea(new LineNumberArea(this))
{
    setObjectName(QStringLiteral("CodeEditor"));
    setFrameShape(QFrame::NoFrame);
    setLineWrapMode(QPlainTextEdit::NoWrap);
    setUndoRedoEnabled(true);
    setTabChangesFocus(false);
    setCursorWidth(2);
    setCenterOnScroll(false);
    setFocusPolicy(Qt::StrongFocus);

    rebuildEditorFont();

    connect(this, &CodeEditor::blockCountChanged, this, [this]() {
        updateLineNumberAreaWidth();
    });
    connect(this, &CodeEditor::updateRequest, this, [this](const QRect& rect, int dy) {
        updateLineNumberArea(rect, dy);
    });
    connect(this, &CodeEditor::cursorPositionChanged, this, [this]() {
        highlightCurrentDecorations();
        Q_EMIT cursorLocationChanged(currentLine(), currentColumn());
    });
    connect(this, &CodeEditor::textChanged, this, [this]() {
        if (!m_searchTerm.isEmpty()) {
            collectSearchMatches();
            highlightCurrentDecorations();
        }
    });

    updateLineNumberAreaWidth();
    highlightCurrentDecorations();
}

void CodeEditor::applyTheme(const ThemePalette& palette)
{
    m_palette = palette;

    QPalette pal = this->palette();
    pal.setColor(QPalette::Base, palette.editor);
    pal.setColor(QPalette::Text, palette.text);
    pal.setColor(QPalette::Highlight, palette.selection);
    pal.setColor(QPalette::HighlightedText, palette.text);
    pal.setColor(QPalette::Window, palette.editor);
    setPalette(pal);

    m_lineNumberArea->update();
    highlightCurrentDecorations();
}

void CodeEditor::setTabWidth(int spaces)
{
    m_tabWidth = qMax(1, spaces);
    const int charWidth = fontMetrics().horizontalAdvance(QLatin1Char(' '));
    setTabStopDistance(charWidth * m_tabWidth);
}

int CodeEditor::tabWidth() const
{
    return m_tabWidth;
}

void CodeEditor::setEditorFontSize(int pointSize)
{
    m_fontSize = qBound(AppInfo::MinFontSize, pointSize, AppInfo::MaxFontSize);
    rebuildEditorFont();
}

int CodeEditor::editorFontSize() const
{
    return m_fontSize;
}

void CodeEditor::setWordWrapEnabled(bool enabled)
{
    setLineWrapMode(enabled ? QPlainTextEdit::WidgetWidth : QPlainTextEdit::NoWrap);
}

int CodeEditor::lineNumberAreaWidth() const
{
    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }
    const int space = 16 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
    return space;
}

void CodeEditor::paintLineNumberArea(QPaintEvent* event)
{
    QPainter painter(m_lineNumberArea);
    painter.fillRect(event->rect(), m_palette.sidebar.isValid() ? m_palette.sidebar : QColor(17, 22, 29));

    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());
    const int current = textCursor().blockNumber();

    painter.setPen(m_palette.lineNumber);
    QFont numberFont = font();
    painter.setFont(numberFont);

    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            const bool isCurrent = blockNumber == current;
            painter.setPen(isCurrent ? m_palette.lineNumberCurrent : m_palette.lineNumber);
            if (isCurrent) {
                QFont currentFont = numberFont;
                currentFont.setBold(true);
                painter.setFont(currentFont);
            } else {
                painter.setFont(numberFont);
            }

            const QString number = QString::number(blockNumber + 1);
            painter.drawText(0, top, m_lineNumberArea->width() - 8, fontMetrics().height(),
                             Qt::AlignRight | Qt::AlignVCenter, number);
        }

        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }

    painter.setPen(m_palette.border);
    painter.drawLine(m_lineNumberArea->width() - 1, event->rect().top(),
                     m_lineNumberArea->width() - 1, event->rect().bottom());
}

void CodeEditor::indentSelection()
{
    applyIndentToLines(true);
}

void CodeEditor::unindentSelection()
{
    applyIndentToLines(false);
}

void CodeEditor::setSearchTerm(const QString& term, bool caseSensitive)
{
    m_searchTerm = term;
    m_searchCaseSensitive = caseSensitive;
    collectSearchMatches();
    if (!m_searchPositions.isEmpty()) {
        const int cursorPos = textCursor().position();
        m_searchIndex = 0;
        for (int i = 0; i < m_searchPositions.size(); ++i) {
            if (m_searchPositions.at(i) >= cursorPos) {
                m_searchIndex = i;
                break;
            }
        }
        selectSearchMatch(m_searchIndex);
    } else {
        m_searchIndex = -1;
        highlightCurrentDecorations();
    }
}

void CodeEditor::findNext()
{
    if (m_searchPositions.isEmpty()) {
        return;
    }
    m_searchIndex = (m_searchIndex + 1) % m_searchPositions.size();
    selectSearchMatch(m_searchIndex);
}

void CodeEditor::findPrevious()
{
    if (m_searchPositions.isEmpty()) {
        return;
    }
    m_searchIndex = (m_searchIndex - 1 + m_searchPositions.size()) % m_searchPositions.size();
    selectSearchMatch(m_searchIndex);
}

bool CodeEditor::replaceCurrent(const QString& replacement)
{
    if (m_searchTerm.isEmpty() || m_searchPositions.isEmpty() || m_searchIndex < 0) {
        return false;
    }

    QTextCursor cursor = textCursor();
    cursor.beginEditBlock();
    if (!cursor.hasSelection()) {
        selectSearchMatch(m_searchIndex);
        cursor = textCursor();
    }
    cursor.insertText(replacement);
    cursor.endEditBlock();
    collectSearchMatches();
    if (!m_searchPositions.isEmpty()) {
        m_searchIndex = qMin(m_searchIndex, m_searchPositions.size() - 1);
        selectSearchMatch(m_searchIndex);
    } else {
        m_searchIndex = -1;
        highlightCurrentDecorations();
    }
    return true;
}

int CodeEditor::replaceAll(const QString& replacement)
{
    if (m_searchTerm.isEmpty()) {
        return 0;
    }

    QTextDocument::FindFlags flags;
    if (m_searchCaseSensitive) {
        flags |= QTextDocument::FindCaseSensitively;
    }

    int count = 0;
    QTextCursor cursor(document());
    cursor.beginEditBlock();
    while (true) {
        QTextCursor found = document()->find(m_searchTerm, cursor, flags);
        if (found.isNull()) {
            break;
        }
        found.insertText(replacement);
        cursor = found;
        ++count;
    }
    cursor.endEditBlock();

    collectSearchMatches();
    highlightCurrentDecorations();
    return count;
}

int CodeEditor::searchMatchCount() const
{
    return m_searchPositions.size();
}

int CodeEditor::currentSearchIndex() const
{
    return m_searchIndex;
}

void CodeEditor::clearSearch()
{
    m_searchTerm.clear();
    m_searchPositions.clear();
    m_searchIndex = -1;
    highlightCurrentDecorations();
}

int CodeEditor::currentLine() const
{
    return textCursor().blockNumber() + 1;
}

int CodeEditor::currentColumn() const
{
    return textCursor().positionInBlock() + 1;
}

void CodeEditor::resizeEvent(QResizeEvent* event)
{
    QPlainTextEdit::resizeEvent(event);
    const QRect cr = contentsRect();
    m_lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), lineNumberAreaWidth(), cr.height()));
}

void CodeEditor::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Tab) {
        indentSelection();
        return;
    }
    if (event->key() == Qt::Key_Backtab) {
        unindentSelection();
        return;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        handleNewLine();
        return;
    }

    QPlainTextEdit::keyPressEvent(event);

    if (event->key() == Qt::Key_BraceRight) {
        QTextCursor cursor = textCursor();
        const QString line = cursor.block().text();
        const QString trimmed = line.trimmed();
        if (trimmed == QLatin1String("}")) {
            const int spaces = leadingSpaces(line);
            if (spaces >= m_tabWidth) {
                cursor.beginEditBlock();
                cursor.movePosition(QTextCursor::StartOfBlock);
                cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, m_tabWidth);
                if (cursor.selectedText().trimmed().isEmpty()) {
                    cursor.removeSelectedText();
                }
                cursor.endEditBlock();
            }
        }
    }
}

void CodeEditor::wheelEvent(QWheelEvent* event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        const int delta = event->angleDelta().y();
        if (delta > 0) {
            setEditorFontSize(m_fontSize + 1);
        } else if (delta < 0) {
            setEditorFontSize(m_fontSize - 1);
        }
        event->accept();
        return;
    }
    QPlainTextEdit::wheelEvent(event);
}

void CodeEditor::changeEvent(QEvent* event)
{
    QPlainTextEdit::changeEvent(event);
    if (event->type() == QEvent::FontChange) {
        updateLineNumberAreaWidth();
    }
}

void CodeEditor::updateLineNumberAreaWidth()
{
    setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

void CodeEditor::updateLineNumberArea(const QRect& rect, int dy)
{
    if (dy) {
        m_lineNumberArea->scroll(0, dy);
    } else {
        m_lineNumberArea->update(0, rect.y(), m_lineNumberArea->width(), rect.height());
    }

    if (rect.contains(viewport()->rect())) {
        updateLineNumberAreaWidth();
    }
}

void CodeEditor::highlightCurrentDecorations()
{
    QList<QTextEdit::ExtraSelection> extras;

    QTextEdit::ExtraSelection line;
    line.format.setBackground(m_palette.currentLine.isValid() ? m_palette.currentLine : QColor(17, 24, 32));
    line.format.setProperty(QTextFormat::FullWidthSelection, true);
    line.cursor = textCursor();
    line.cursor.clearSelection();
    extras.append(line);

    const int limit = qMin(m_searchPositions.size(), AppInfo::MaxSearchHighlights);
    for (int i = 0; i < limit; ++i) {
        QTextEdit::ExtraSelection match;
        match.format.setBackground(i == m_searchIndex ? m_palette.findCurrent : m_palette.findMatch);
        QTextCursor cursor(document());
        cursor.setPosition(m_searchPositions.at(i));
        cursor.setPosition(m_searchPositions.at(i) + m_searchTerm.size(), QTextCursor::KeepAnchor);
        match.cursor = cursor;
        extras.append(match);
    }

    setExtraSelections(extras);
}

void CodeEditor::handleNewLine()
{
    const QTextCursor cursor = textCursor();
    const QString line = cursor.block().text().left(cursor.positionInBlock());
    QString indent = indentOfLine(line);
    const QString trimmed = line.trimmed();
    if (trimmed.endsWith(QLatin1Char('{')) || trimmed.endsWith(QLatin1Char(':'))) {
        indent += spacesForTab();
    }

    textCursor().insertText(QLatin1Char('\n') + indent);
}

QString CodeEditor::indentOfLine(const QString& line) const
{
    QString indent;
    for (const QChar ch : line) {
        if (ch == QLatin1Char(' ') || ch == QLatin1Char('\t')) {
            indent.append(ch == QLatin1Char('\t') ? spacesForTab() : QString(ch));
        } else {
            break;
        }
    }
    return indent;
}

QString CodeEditor::spacesForTab() const
{
    return QString(m_tabWidth, QLatin1Char(' '));
}

void CodeEditor::applyIndentToLines(bool add)
{
    QTextCursor cursor = textCursor();
    cursor.beginEditBlock();

    if (!cursor.hasSelection()) {
        if (add) {
            cursor.insertText(spacesForTab());
        } else {
            cursor.movePosition(QTextCursor::StartOfBlock);
            const QString line = cursor.block().text();
            const int removeCount = qMin(m_tabWidth, leadingSpaces(line));
            if (removeCount > 0) {
                cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, removeCount);
                cursor.removeSelectedText();
            }
        }
        cursor.endEditBlock();
        return;
    }

    const int start = cursor.selectionStart();
    const int end = cursor.selectionEnd();
    cursor.setPosition(start);
    const int firstBlock = cursor.blockNumber();
    cursor.setPosition(end);
    int lastBlock = cursor.blockNumber();
    if (cursor.positionInBlock() == 0 && lastBlock > firstBlock) {
        --lastBlock;
    }

    cursor.setPosition(start);
    cursor.movePosition(QTextCursor::StartOfBlock);
    for (int block = firstBlock; block <= lastBlock; ++block) {
        cursor.movePosition(QTextCursor::StartOfBlock);
        if (add) {
            cursor.insertText(spacesForTab());
        } else {
            const QString line = cursor.block().text();
            const int removeCount = qMin(m_tabWidth, leadingSpaces(line));
            if (removeCount > 0) {
                cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, removeCount);
                cursor.removeSelectedText();
            }
        }
        cursor.movePosition(QTextCursor::NextBlock);
    }

    cursor.endEditBlock();
}

void CodeEditor::collectSearchMatches()
{
    m_searchPositions.clear();
    if (m_searchTerm.isEmpty()) {
        return;
    }

    QTextDocument::FindFlags flags;
    if (m_searchCaseSensitive) {
        flags |= QTextDocument::FindCaseSensitively;
    }

    QTextCursor cursor(document());
    while (true) {
        QTextCursor found = document()->find(m_searchTerm, cursor, flags);
        if (found.isNull()) {
            break;
        }
        m_searchPositions.append(found.selectionStart());
        cursor = found;
        cursor.setPosition(found.selectionEnd());
    }
}

void CodeEditor::selectSearchMatch(int index)
{
    if (index < 0 || index >= m_searchPositions.size()) {
        return;
    }
    QTextCursor cursor(document());
    cursor.setPosition(m_searchPositions.at(index));
    cursor.setPosition(m_searchPositions.at(index) + m_searchTerm.size(), QTextCursor::KeepAnchor);
    setTextCursor(cursor);
    centerCursor();
    highlightCurrentDecorations();
}

void CodeEditor::rebuildEditorFont()
{
    setFont(editorFont(m_fontSize));
    setTabWidth(m_tabWidth);
    updateLineNumberAreaWidth();
}

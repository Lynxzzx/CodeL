#include "editor/EditorWidget.h"

#include "editor/CodeEditor.h"
#include "editor/SyntaxHighlighter.h"
#include "filesystem/FileManager.h"
#include "utils/PathUtils.h"

#include <QSignalBlocker>
#include <QVBoxLayout>

EditorWidget::EditorWidget(QWidget* parent)
    : QWidget(parent)
    , m_editor(new CodeEditor(this))
    , m_highlighter(new SyntaxHighlighter(m_editor->document()))
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_editor);

    connect(m_editor, &QPlainTextEdit::modificationChanged, this, [this](bool changed) {
        Q_EMIT modificationChanged(changed);
    });
    connect(m_editor, &CodeEditor::cursorLocationChanged, this, &EditorWidget::cursorPositionChanged);
}

CodeEditor* EditorWidget::editor() const
{
    return m_editor;
}

QString EditorWidget::filePath() const
{
    return m_filePath;
}

void EditorWidget::setFilePath(const QString& path)
{
    m_filePath = path;
    m_untitled = path.isEmpty();
    refreshLanguage();
    Q_EMIT filePathChanged(m_filePath);
}

bool EditorWidget::isUntitled() const
{
    return m_untitled;
}

bool EditorWidget::isModified() const
{
    return m_editor->document()->isModified();
}

void EditorWidget::setModified(bool modified)
{
    m_editor->document()->setModified(modified);
}

Language EditorWidget::language() const
{
    return m_language;
}

QString EditorWidget::displayName() const
{
    if (m_untitled || m_filePath.isEmpty()) {
        return QStringLiteral("untitled");
    }
    return PathUtils::fileName(m_filePath);
}

QString EditorWidget::tabTitle() const
{
    const QString name = displayName();
    return isModified() ? (name + QStringLiteral(" •")) : name;
}

bool EditorWidget::loadFromDisk()
{
    m_lastError.clear();
    if (m_filePath.isEmpty()) {
        m_lastError = QStringLiteral("Could not open file.\nNo path was provided.");
        return false;
    }

    const FileManager::Result result = FileManager::readTextFile(m_filePath);
    if (!result.ok) {
        m_lastError = result.error;
        return false;
    }

    const QSignalBlocker blocker(m_editor);
    m_editor->setPlainText(result.text);
    m_untitled = false;
    refreshLanguage();
    setModified(false);
    Q_EMIT filePathChanged(m_filePath);
    return true;
}

bool EditorWidget::saveToDisk()
{
    if (m_untitled || m_filePath.isEmpty()) {
        m_lastError = QStringLiteral("Could not save file.\nThis buffer has no path yet.");
        return false;
    }
    return saveToPath(m_filePath);
}

bool EditorWidget::saveToPath(const QString& path)
{
    m_lastError.clear();
    const FileManager::Result result = FileManager::writeTextFile(path, m_editor->toPlainText());
    if (!result.ok) {
        m_lastError = result.error;
        return false;
    }

    m_filePath = path;
    m_untitled = false;
    refreshLanguage();
    setModified(false);
    Q_EMIT filePathChanged(m_filePath);
    return true;
}

QString EditorWidget::lastError() const
{
    return m_lastError;
}

void EditorWidget::applyTheme(const ThemePalette& palette)
{
    m_editor->applyTheme(palette);
    m_highlighter->applyTheme(palette);
}

void EditorWidget::setEditorFontSize(int pointSize)
{
    m_editor->setEditorFontSize(pointSize);
}

void EditorWidget::setTabWidth(int spaces)
{
    m_editor->setTabWidth(spaces);
}

void EditorWidget::setWordWrapEnabled(bool enabled)
{
    m_editor->setWordWrapEnabled(enabled);
}

void EditorWidget::refreshLanguage()
{
    m_language = m_untitled ? Language::PlainText : detectLanguage(m_filePath);
    m_highlighter->setLanguage(m_language);
}

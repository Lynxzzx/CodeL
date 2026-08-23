#include "editor/EditorTabManager.h"

#include "editor/CodeEditor.h"
#include "editor/EditorWidget.h"
#include "utils/PathUtils.h"

#include <QFileInfo>
#include <QMessageBox>
#include <QTabBar>

EditorTabManager::EditorTabManager(QWidget* parent)
    : QTabWidget(parent)
{
    setObjectName(QStringLiteral("EditorTabManager"));
    setDocumentMode(true);
    setTabsClosable(true);
    setMovable(true);
    setElideMode(Qt::ElideRight);
    tabBar()->setExpanding(false);
    tabBar()->setUsesScrollButtons(true);

    connect(this, &QTabWidget::currentChanged, this, [this](int index) {
        Q_EMIT editorActivated(editorAt(index));
    });
    connect(this, &QTabWidget::tabCloseRequested, this, [this](int index) {
        closeTab(index);
    });
}

EditorWidget* EditorTabManager::currentEditor() const
{
    return editorAt(currentIndex());
}

EditorWidget* EditorTabManager::editorAt(int index) const
{
    return qobject_cast<EditorWidget*>(widget(index));
}

int EditorTabManager::findTab(const QString& filePath) const
{
    const QString canonical = QFileInfo(filePath).exists()
        ? QFileInfo(filePath).canonicalFilePath()
        : QFileInfo(filePath).absoluteFilePath();

    for (int i = 0; i < count(); ++i) {
        EditorWidget* editor = editorAt(i);
        if (!editor || editor->isUntitled()) {
            continue;
        }
        const QString other = QFileInfo(editor->filePath()).exists()
            ? QFileInfo(editor->filePath()).canonicalFilePath()
            : QFileInfo(editor->filePath()).absoluteFilePath();
        if (other.compare(canonical, Qt::CaseInsensitive) == 0) {
            return i;
        }
    }
    return -1;
}

bool EditorTabManager::hasEditors() const
{
    return count() > 0;
}

EditorWidget* EditorTabManager::createUntitled()
{
    auto* editor = new EditorWidget(this);
    attachEditor(editor);
    editor->setFilePath(QString());
    const QString title = nextUntitledName();
    const int index = addTab(editor, title);
    setTabToolTip(index, title);
    setCurrentIndex(index);
    editor->editor()->setFocus();
    return editor;
}

EditorWidget* EditorTabManager::openFile(const QString& path, QString* error)
{
    const int existing = findTab(path);
    if (existing >= 0) {
        setCurrentIndex(existing);
        return editorAt(existing);
    }

    auto* editor = new EditorWidget(this);
    attachEditor(editor);
    editor->setFilePath(path);
    if (!editor->loadFromDisk()) {
        if (error) {
            *error = editor->lastError();
        }
        editor->deleteLater();
        return nullptr;
    }

    const int index = addTab(editor, editor->tabTitle());
    setTabToolTip(index, PathUtils::nativePath(editor->filePath()));
    setCurrentIndex(index);
    editor->editor()->setFocus();
    return editor;
}

bool EditorTabManager::saveCurrent()
{
    EditorWidget* editor = currentEditor();
    if (!editor) {
        return false;
    }
    if (editor->isUntitled()) {
        return false;
    }
    if (!editor->saveToDisk()) {
        QMessageBox::critical(this, QStringLiteral("Save failed"), editor->lastError());
        return false;
    }
    updateTabTitle(currentIndex());
    return true;
}

bool EditorTabManager::saveCurrentAs(const QString& path)
{
    EditorWidget* editor = currentEditor();
    if (!editor) {
        return false;
    }
    if (!editor->saveToPath(path)) {
        QMessageBox::critical(this, QStringLiteral("Save failed"), editor->lastError());
        return false;
    }
    updateTabTitle(currentIndex());
    return true;
}

bool EditorTabManager::closeTab(int index)
{
    EditorWidget* editor = editorAt(index);
    if (!editor) {
        return true;
    }

    const int decision = confirmClose(editor);
    if (decision == QMessageBox::Cancel) {
        return false;
    }
    if (decision == QMessageBox::Save) {
        bool saved = false;
        if (editor->isUntitled()) {
            setCurrentWidget(editor);
            saved = m_saveAsHandler && m_saveAsHandler(editor);
        } else {
            saved = editor->saveToDisk();
            if (!saved) {
                QMessageBox::critical(this, QStringLiteral("Save failed"), editor->lastError());
            }
        }
        if (!saved) {
            return false;
        }
    }

    removeTab(index);
    editor->deleteLater();
    if (count() == 0) {
        Q_EMIT lastTabClosed();
    }
    return true;
}

bool EditorTabManager::closeCurrent()
{
    if (currentIndex() < 0) {
        return true;
    }
    return closeTab(currentIndex());
}

bool EditorTabManager::closeAll()
{
    while (count() > 0) {
        if (!closeTab(count() - 1)) {
            return false;
        }
    }
    return true;
}

void EditorTabManager::setSaveAsHandler(const std::function<bool(EditorWidget*)>& handler)
{
    m_saveAsHandler = handler;
}

void EditorTabManager::applyTheme(const ThemePalette& palette)
{
    m_palette = palette;
    for (int i = 0; i < count(); ++i) {
        if (EditorWidget* editor = editorAt(i)) {
            editor->applyTheme(palette);
        }
    }
}

void EditorTabManager::setEditorFontSize(int pointSize)
{
    m_fontSize = pointSize;
    for (int i = 0; i < count(); ++i) {
        if (EditorWidget* editor = editorAt(i)) {
            editor->setEditorFontSize(pointSize);
        }
    }
}

void EditorTabManager::setTabWidth(int spaces)
{
    m_tabWidth = spaces;
    for (int i = 0; i < count(); ++i) {
        if (EditorWidget* editor = editorAt(i)) {
            editor->setTabWidth(spaces);
        }
    }
}

void EditorTabManager::setWordWrapEnabled(bool enabled)
{
    m_wordWrap = enabled;
    for (int i = 0; i < count(); ++i) {
        if (EditorWidget* editor = editorAt(i)) {
            editor->setWordWrapEnabled(enabled);
        }
    }
}

void EditorTabManager::updateTabTitle(int index)
{
    EditorWidget* editor = editorAt(index);
    if (!editor) {
        return;
    }
    setTabText(index, editor->tabTitle());
    setTabToolTip(index, editor->isUntitled() ? editor->displayName()
                                              : PathUtils::nativePath(editor->filePath()));
}

void EditorTabManager::attachEditor(EditorWidget* editor)
{
    editor->applyTheme(m_palette);
    editor->setEditorFontSize(m_fontSize);
    editor->setTabWidth(m_tabWidth);
    editor->setWordWrapEnabled(m_wordWrap);

    connect(editor, &EditorWidget::modificationChanged, this, [this, editor]() {
        const int index = indexOf(editor);
        if (index >= 0) {
            updateTabTitle(index);
        }
        Q_EMIT modificationStatusChanged();
    });
    connect(editor, &EditorWidget::filePathChanged, this, [this, editor]() {
        const int index = indexOf(editor);
        if (index >= 0) {
            updateTabTitle(index);
        }
    });
}

QString EditorTabManager::nextUntitledName()
{
    ++m_untitledCounter;
    if (m_untitledCounter == 1) {
        return QStringLiteral("untitled");
    }
    return QStringLiteral("untitled-%1").arg(m_untitledCounter);
}

int EditorTabManager::confirmClose(EditorWidget* editor)
{
    if (!editor->isModified()) {
        return QMessageBox::Discard;
    }

    QMessageBox box(this);
    box.setWindowTitle(QStringLiteral("Unsaved changes"));
    box.setText(QStringLiteral("Save changes to %1?").arg(editor->displayName()));
    box.setIcon(QMessageBox::Question);
    box.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    box.setDefaultButton(QMessageBox::Save);
    return box.exec();
}

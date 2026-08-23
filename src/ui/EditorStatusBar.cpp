#include "ui/EditorStatusBar.h"

#include <QHBoxLayout>
#include <QLabel>

EditorStatusBar::EditorStatusBar(QWidget* parent)
    : QWidget(parent)
    , m_position(new QLabel(this))
    , m_indent(new QLabel(this))
    , m_encoding(new QLabel(this))
    , m_language(new QLabel(this))
{
    setObjectName(QStringLiteral("EditorStatusBar"));
    setFixedHeight(26);

    m_position->setMinimumWidth(110);
    m_indent->setMinimumWidth(80);
    m_encoding->setMinimumWidth(56);
    m_language->setMinimumWidth(80);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 0, 14, 0);
    layout->setSpacing(18);
    layout->addWidget(m_position);
    layout->addStretch();
    layout->addWidget(m_indent);
    layout->addWidget(m_encoding);
    layout->addWidget(m_language);

    setIdle();
}

void EditorStatusBar::setCursorPosition(int line, int column)
{
    m_position->setText(QStringLiteral("Ln %1, Col %2").arg(line).arg(column));
}

void EditorStatusBar::setTabWidth(int spaces)
{
    m_indent->setText(QStringLiteral("Spaces: %1").arg(spaces));
}

void EditorStatusBar::setEncoding(const QString& encoding)
{
    m_encoding->setText(encoding);
}

void EditorStatusBar::setLanguage(const QString& language)
{
    m_language->setText(language);
}

void EditorStatusBar::setIdle()
{
    m_position->setText(QStringLiteral("Ready"));
    m_indent->setText(QStringLiteral("Spaces: 4"));
    m_encoding->setText(QStringLiteral("UTF-8"));
    m_language->setText(QStringLiteral("—"));
}

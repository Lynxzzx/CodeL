#include "ui/FindReplaceBar.h"

#include "utils/IconFactory.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

FindReplaceBar::FindReplaceBar(QWidget* parent)
    : QWidget(parent)
    , m_findEdit(new QLineEdit(this))
    , m_replaceEdit(new QLineEdit(this))
    , m_status(new QLabel(this))
    , m_caseBox(new QCheckBox(QStringLiteral("Aa"), this))
    , m_replaceRow(new QWidget(this))
{
    setObjectName(QStringLiteral("FindReplaceBar"));
    hide();

    m_findEdit->setPlaceholderText(QStringLiteral("Find"));
    m_replaceEdit->setPlaceholderText(QStringLiteral("Replace"));
    m_findEdit->setClearButtonEnabled(true);
    m_caseBox->setToolTip(QStringLiteral("Match case"));
    m_status->setMinimumWidth(72);
    m_status->setAlignment(Qt::AlignCenter);
    m_status->setStyleSheet(QStringLiteral("color: #8B949E;"));

    auto* prev = new QToolButton(this);
    prev->setText(QStringLiteral("<"));
    prev->setToolTip(QStringLiteral("Previous (Shift+Enter)"));
    prev->setAutoRaise(true);

    auto* next = new QToolButton(this);
    next->setText(QStringLiteral(">"));
    next->setToolTip(QStringLiteral("Next (Enter)"));
    next->setAutoRaise(true);

    auto* closeButton = new QToolButton(this);
    closeButton->setIcon(IconFactory::icon(IconFactory::Kind::Close, 12));
    closeButton->setToolTip(QStringLiteral("Close (Esc)"));
    closeButton->setAutoRaise(true);

    auto* findRow = new QHBoxLayout();
    findRow->setContentsMargins(10, 8, 10, 4);
    findRow->setSpacing(8);
    findRow->addWidget(m_findEdit, 1);
    findRow->addWidget(m_caseBox);
    findRow->addWidget(m_status);
    findRow->addWidget(prev);
    findRow->addWidget(next);
    findRow->addWidget(closeButton);

    auto* replaceButton = new QPushButton(QStringLiteral("Replace"), this);
    auto* replaceAllButton = new QPushButton(QStringLiteral("Replace All"), this);
    replaceButton->setMinimumWidth(88);
    replaceAllButton->setMinimumWidth(88);

    auto* replaceLayout = new QHBoxLayout(m_replaceRow);
    replaceLayout->setContentsMargins(10, 0, 10, 8);
    replaceLayout->setSpacing(8);
    replaceLayout->addWidget(m_replaceEdit, 1);
    replaceLayout->addWidget(replaceButton);
    replaceLayout->addWidget(replaceAllButton);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addLayout(findRow);
    layout->addWidget(m_replaceRow);

    connect(m_findEdit, &QLineEdit::textChanged, this, [this](const QString& text) {
        Q_EMIT findRequested(text, caseSensitive());
    });
    connect(m_caseBox, &QCheckBox::toggled, this, [this]() {
        Q_EMIT findRequested(findText(), caseSensitive());
    });
    connect(m_findEdit, &QLineEdit::returnPressed, this, &FindReplaceBar::findNextRequested);
    connect(next, &QToolButton::clicked, this, &FindReplaceBar::findNextRequested);
    connect(prev, &QToolButton::clicked, this, &FindReplaceBar::findPreviousRequested);
    connect(replaceButton, &QPushButton::clicked, this, &FindReplaceBar::replaceRequested);
    connect(replaceAllButton, &QPushButton::clicked, this, &FindReplaceBar::replaceAllRequested);
    connect(closeButton, &QToolButton::clicked, this, &FindReplaceBar::closeBar);

    setReplaceVisible(false);
}

void FindReplaceBar::openFind()
{
    setReplaceVisible(false);
    show();
    m_findEdit->setFocus();
    m_findEdit->selectAll();
    Q_EMIT findRequested(findText(), caseSensitive());
}

void FindReplaceBar::openReplace()
{
    setReplaceVisible(true);
    show();
    if (m_findEdit->text().isEmpty()) {
        m_findEdit->setFocus();
    } else {
        m_replaceEdit->setFocus();
        m_replaceEdit->selectAll();
    }
    Q_EMIT findRequested(findText(), caseSensitive());
}

void FindReplaceBar::closeBar()
{
    hide();
    Q_EMIT closed();
}

bool FindReplaceBar::isOpen() const
{
    return isVisible();
}

QString FindReplaceBar::findText() const
{
    return m_findEdit->text();
}

QString FindReplaceBar::replaceText() const
{
    return m_replaceEdit->text();
}

bool FindReplaceBar::caseSensitive() const
{
    return m_caseBox->isChecked();
}

void FindReplaceBar::setMatchStatus(int currentIndex, int total)
{
    if (m_findEdit->text().isEmpty()) {
        m_status->clear();
        return;
    }
    if (total <= 0) {
        m_status->setText(QStringLiteral("No results"));
        return;
    }
    m_status->setText(QStringLiteral("%1 of %2").arg(currentIndex + 1).arg(total));
}

void FindReplaceBar::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        closeBar();
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        if (event->modifiers() & Qt::ShiftModifier) {
            Q_EMIT findPreviousRequested();
        } else {
            Q_EMIT findNextRequested();
        }
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

void FindReplaceBar::setReplaceVisible(bool visible)
{
    m_replaceRow->setVisible(visible);
}

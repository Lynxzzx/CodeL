#include "ui/WelcomePage.h"

#include "core/AppInfo.h"
#include "utils/IconFactory.h"
#include "utils/PathUtils.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

WelcomePage::WelcomePage(QWidget* parent)
    : QWidget(parent)
    , m_recentList(new QListWidget(this))
{
    setObjectName(QStringLiteral("WelcomePage"));

    auto* logo = new QLabel(this);
    logo->setPixmap(IconFactory::logo(72));
    logo->setAlignment(Qt::AlignCenter);

    auto* title = new QLabel(QString::fromLatin1(AppInfo::Name), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(28);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);

    auto* tagline = new QLabel(QString::fromLatin1(AppInfo::Tagline), this);
    QFont tagFont = tagline->font();
    tagFont.setPointSize(12);
    tagline->setFont(tagFont);
    tagline->setAlignment(Qt::AlignCenter);
    tagline->setStyleSheet(QStringLiteral("color: #8B949E;"));

    auto* openFile = new QPushButton(QStringLiteral("Open File"), this);
    auto* openFolder = new QPushButton(QStringLiteral("Open Folder"), this);
    auto* newFile = new QPushButton(QStringLiteral("New File"), this);
    openFolder->setProperty("primary", true);
    openFile->setMinimumWidth(130);
    openFolder->setMinimumWidth(130);
    newFile->setMinimumWidth(130);

    auto* buttons = new QHBoxLayout();
    buttons->setSpacing(12);
    buttons->addStretch();
    buttons->addWidget(openFile);
    buttons->addWidget(openFolder);
    buttons->addWidget(newFile);
    buttons->addStretch();

    auto* recentLabel = new QLabel(QStringLiteral("Recent Files"), this);
    QFont recentFont = recentLabel->font();
    recentFont.setBold(true);
    recentLabel->setFont(recentFont);
    recentLabel->setAlignment(Qt::AlignHCenter);

    m_recentList->setObjectName(QStringLiteral("RecentFiles"));
    m_recentList->setMaximumWidth(420);
    m_recentList->setMinimumHeight(160);
    m_recentList->setFocusPolicy(Qt::NoFocus);

    auto* recentWrap = new QHBoxLayout();
    recentWrap->addStretch();
    recentWrap->addWidget(m_recentList, 1);
    recentWrap->addStretch();

    auto* credit = new QLabel(QString::fromLatin1(AppInfo::Credits), this);
    credit->setAlignment(Qt::AlignCenter);
    credit->setStyleSheet(QStringLiteral("color: #8B949E;"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 40, 32, 24);
    layout->addStretch();
    layout->addWidget(logo, 0, Qt::AlignHCenter);
    layout->addSpacing(12);
    layout->addWidget(title);
    layout->addSpacing(4);
    layout->addWidget(tagline);
    layout->addSpacing(28);
    layout->addLayout(buttons);
    layout->addSpacing(36);
    layout->addWidget(recentLabel);
    layout->addSpacing(8);
    layout->addLayout(recentWrap);
    layout->addStretch();
    layout->addWidget(credit);

    connect(openFile, &QPushButton::clicked, this, &WelcomePage::openFileRequested);
    connect(openFolder, &QPushButton::clicked, this, &WelcomePage::openFolderRequested);
    connect(newFile, &QPushButton::clicked, this, &WelcomePage::newFileRequested);
    connect(m_recentList, &QListWidget::itemActivated, this, [this](QListWidgetItem* item) {
        if (item) {
            Q_EMIT recentFileClicked(item->data(Qt::UserRole).toString());
        }
    });
    connect(m_recentList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        if (item) {
            Q_EMIT recentFileClicked(item->data(Qt::UserRole).toString());
        }
    });

    setRecentFiles({});
}

void WelcomePage::setRecentFiles(const QStringList& files)
{
    m_recentList->clear();
    if (files.isEmpty()) {
        auto* empty = new QListWidgetItem(QStringLiteral("No recent files"), m_recentList);
        empty->setFlags(Qt::NoItemFlags);
        empty->setTextAlignment(Qt::AlignCenter);
        return;
    }

    for (const QString& path : files) {
        auto* item = new QListWidgetItem(PathUtils::fileName(path), m_recentList);
        item->setData(Qt::UserRole, path);
        item->setToolTip(PathUtils::nativePath(path));
        item->setIcon(IconFactory::icon(IconFactory::Kind::File, 14));
    }
}

#include "ui/AboutDialog.h"

#include "core/AppInfo.h"
#include "utils/IconFactory.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

AboutDialog::AboutDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("About CodeL"));
    setModal(true);
    setFixedSize(380, 360);
    setObjectName(QStringLiteral("AboutDialog"));

    auto* logo = new QLabel(this);
    logo->setPixmap(IconFactory::logo(64));
    logo->setAlignment(Qt::AlignCenter);

    auto* name = new QLabel(QString::fromLatin1(AppInfo::Name), this);
    QFont nameFont = name->font();
    nameFont.setPointSize(20);
    nameFont.setBold(true);
    name->setFont(nameFont);
    name->setAlignment(Qt::AlignCenter);

    auto* description = new QLabel(QString::fromLatin1(AppInfo::Description), this);
    description->setAlignment(Qt::AlignCenter);
    description->setStyleSheet(QStringLiteral("color: #8B949E;"));

    auto* version = new QLabel(QStringLiteral("Version %1").arg(QString::fromLatin1(AppInfo::Version)), this);
    version->setAlignment(Qt::AlignCenter);

    auto* credits = new QLabel(QString::fromLatin1(AppInfo::Credits), this);
    QFont creditFont = credits->font();
    creditFont.setBold(true);
    credits->setFont(creditFont);
    credits->setAlignment(Qt::AlignCenter);

    auto* built = new QLabel(QString::fromLatin1(AppInfo::BuiltWith), this);
    built->setAlignment(Qt::AlignCenter);
    built->setStyleSheet(QStringLiteral("color: #8B949E;"));

    auto* closeButton = new QPushButton(QStringLiteral("Close"), this);
    closeButton->setProperty("primary", true);
    closeButton->setDefault(true);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(28, 28, 28, 20);
    layout->setSpacing(8);
    layout->addWidget(logo);
    layout->addSpacing(6);
    layout->addWidget(name);
    layout->addWidget(description);
    layout->addSpacing(8);
    layout->addWidget(version);
    layout->addSpacing(10);
    layout->addWidget(credits);
    layout->addWidget(built);
    layout->addStretch();
    layout->addWidget(closeButton, 0, Qt::AlignHCenter);

    connect(closeButton, &QPushButton::clicked, this, &AboutDialog::accept);
}

#include "app/Application.h"

#include "app/MainWindow.h"
#include "core/AppInfo.h"
#include "utils/IconFactory.h"

#include <QFont>
#include <QStyleFactory>

Application::Application(int& argc, char** argv)
    : m_app(argc, argv)
    , m_recentFiles(m_settings)
{
    m_app.setApplicationName(QString::fromLatin1(AppInfo::Name));
    m_app.setApplicationDisplayName(QString::fromLatin1(AppInfo::Name));
    m_app.setApplicationVersion(QString::fromLatin1(AppInfo::Version));
    m_app.setOrganizationName(QString::fromLatin1(AppInfo::Organization));
    m_app.setOrganizationDomain(QStringLiteral("codel.local"));
    m_app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    QFont uiFont(QStringLiteral("Segoe UI"));
    uiFont.setPointSize(10);
    m_app.setFont(uiFont);

    applyCurrentTheme();
    m_app.setWindowIcon(IconFactory::appIcon());

    m_window = new MainWindow(*this);
}

Application::~Application()
{
    delete m_window;
}

int Application::exec()
{
    if (m_window) {
        m_window->show();
    }
    return m_app.exec();
}

SettingsManager& Application::settings()
{
    return m_settings;
}

ThemeManager& Application::theme()
{
    return m_theme;
}

RecentFilesManager& Application::recentFiles()
{
    return m_recentFiles;
}

QApplication& Application::qtApp()
{
    return m_app;
}

void Application::applyCurrentTheme()
{
    QString themeId = m_settings.themeId();
    if (!m_theme.applyTheme(themeId)) {
        themeId = QStringLiteral("dark");
        m_theme.applyTheme(themeId);
        m_settings.setThemeId(themeId);
    }

    const ThemePalette& palette = m_theme.palette();
    IconFactory::setColors(palette.accent, palette.text, palette.textSecondary);
    m_app.setStyleSheet(m_theme.stylesheet());
}

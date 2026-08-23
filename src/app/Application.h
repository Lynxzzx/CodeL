#pragma once

#include "core/RecentFilesManager.h"
#include "core/SettingsManager.h"
#include "core/ThemeManager.h"

#include <QApplication>

class MainWindow;

class Application {
public:
    Application(int& argc, char** argv);
    ~Application();

    int exec();

    SettingsManager& settings();
    ThemeManager& theme();
    RecentFilesManager& recentFiles();
    QApplication& qtApp();

private:
    void applyCurrentTheme();

    QApplication m_app;
    SettingsManager m_settings;
    ThemeManager m_theme;
    RecentFilesManager m_recentFiles;
    MainWindow* m_window = nullptr;
};

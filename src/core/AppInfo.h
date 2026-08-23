#pragma once

namespace AppInfo {

inline constexpr const char* Name = "CodeL";
inline constexpr const char* Version = "1.0.0";
inline constexpr const char* Organization = "Lynx";
inline constexpr const char* Tagline = "Your code, anywhere.";
inline constexpr const char* Description = "A modern lightweight code editor.";
inline constexpr const char* Credits = "Created by Lynx";
inline constexpr const char* BuiltWith = "Built with C++ and Qt.";

inline constexpr int DefaultFontSize = 13;
inline constexpr int MinFontSize = 8;
inline constexpr int MaxFontSize = 32;
inline constexpr int DefaultTabWidth = 4;
inline constexpr int RecentFilesLimit = 10;
inline constexpr int MinWindowWidth = 960;
inline constexpr int MinWindowHeight = 600;
inline constexpr int DefaultWindowWidth = 1280;
inline constexpr int DefaultWindowHeight = 800;
inline constexpr int DefaultSidebarWidth = 260;
inline constexpr int MinSidebarWidth = 180;
inline constexpr int LargeFileWarnBytes = 8 * 1024 * 1024;
inline constexpr int MaxSearchHighlights = 400;

} // namespace AppInfo

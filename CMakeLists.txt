cmake_minimum_required(VERSION 3.16)

project(CodeL
    VERSION 1.0.0
    DESCRIPTION "A modern lightweight code editor"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC OFF)

if(MINGW)
    add_compile_options(-Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(CODEL_SOURCES
    src/main.cpp

    src/app/Application.cpp
    src/app/MainWindow.cpp

    src/core/SettingsManager.cpp
    src/core/RecentFilesManager.cpp
    src/core/ThemeManager.cpp

    src/editor/Language.cpp
    src/editor/CodeEditor.cpp
    src/editor/LineNumberArea.cpp
    src/editor/SyntaxHighlighter.cpp
    src/editor/EditorWidget.cpp
    src/editor/EditorTabManager.cpp

    src/filesystem/FileManager.cpp
    src/filesystem/FileExplorer.cpp

    src/ui/WelcomePage.cpp
    src/ui/AboutDialog.cpp
    src/ui/FindReplaceBar.cpp
    src/ui/EditorStatusBar.cpp

    src/utils/IconFactory.cpp
    src/utils/PathUtils.cpp
)

set(CODEL_HEADERS
    src/core/AppInfo.h
    src/app/Application.h
    src/app/MainWindow.h
    src/core/SettingsManager.h
    src/core/RecentFilesManager.h
    src/core/ThemeManager.h
    src/editor/Language.h
    src/editor/CodeEditor.h
    src/editor/LineNumberArea.h
    src/editor/SyntaxHighlighter.h
    src/editor/EditorWidget.h
    src/editor/EditorTabManager.h
    src/filesystem/FileManager.h
    src/filesystem/FileExplorer.h
    src/ui/WelcomePage.h
    src/ui/AboutDialog.h
    src/ui/FindReplaceBar.h
    src/ui/EditorStatusBar.h
    src/utils/IconFactory.h
    src/utils/PathUtils.h
)

qt_add_executable(CodeL
    ${CODEL_SOURCES}
    ${CODEL_HEADERS}
    resources/resources.qrc
)

set_target_properties(CodeL PROPERTIES
    OUTPUT_NAME "CodeL"
    WIN32_EXECUTABLE TRUE
)

target_include_directories(CodeL PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(CodeL PRIVATE
    CODEL_VERSION="${PROJECT_VERSION}"
    QT_NO_KEYWORDS
)

target_link_libraries(CodeL PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

if(MINGW)
    target_link_options(CodeL PRIVATE -mwindows)
endif()

if(WIN32)
    get_filename_component(CODEL_QT_BIN_DIR "${Qt6_DIR}/../../../bin" ABSOLUTE)
    find_program(WINDEPLOYQT_EXECUTABLE
        NAMES windeployqt6 windeployqt
        HINTS "${CODEL_QT_BIN_DIR}"
    )

    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET CodeL POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E env
                "PATH=${CODEL_QT_BIN_DIR};$ENV{PATH}"
                "${WINDEPLOYQT_EXECUTABLE}"
                --compiler-runtime
                --no-translations
                --no-system-d3d-compiler
                --no-system-dxc-compiler
                "$<TARGET_FILE:CodeL>"
            COMMENT "Deploying Qt runtime next to CodeL.exe"
        )
    endif()

    get_filename_component(CODEL_MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET CodeL POST_BUILD
        COMMAND "${CMAKE_COMMAND}"
            -DAPP_DIR="$<TARGET_FILE_DIR:CodeL>"
            -DMINGW_BIN="${CODEL_MINGW_BIN_DIR}"
            -DOBJDUMP="${CODEL_MINGW_BIN_DIR}/objdump.exe"
            -P "${CMAKE_SOURCE_DIR}/cmake/DeployWindowsRuntime.cmake"
        COMMENT "Copying all MinGW/Qt dependency DLLs next to CodeL.exe"
    )
endif()

include(GNUInstallDirs)
install(TARGETS CodeL
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

#pragma once

#include <QColor>
#include <QIcon>
#include <QPixmap>
#include <QString>

class IconFactory {
public:
    enum class Kind {
        App,
        File,
        Folder,
        NewFile,
        Save,
        Search,
        Close,
        Explorer,
        OpenFile,
        OpenFolder,
        Refresh,
        Plus
    };

    static void setColors(const QColor& accent, const QColor& foreground, const QColor& muted);
    static QIcon icon(Kind kind, int size = 16);
    static QPixmap logo(int size);
    static QIcon appIcon();

private:
    static QPixmap paint(Kind kind, int size);
};

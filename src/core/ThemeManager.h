#pragma once

#include <QColor>
#include <QHash>
#include <QObject>
#include <QString>
#include <QStringList>

struct ThemePalette {
    QString id;
    QString displayName;

    QColor background;
    QColor sidebar;
    QColor editor;
    QColor elevated;
    QColor border;
    QColor text;
    QColor textSecondary;
    QColor accent;
    QColor accentHover;
    QColor accentMuted;
    QColor inputBg;
    QColor currentLine;
    QColor selection;
    QColor lineNumber;
    QColor lineNumberCurrent;
    QColor findMatch;
    QColor findCurrent;
    QColor scrollbar;
    QColor scrollbarHover;

    QColor keyword;
    QColor type;
    QColor string;
    QColor comment;
    QColor number;
    QColor function;
    QColor preprocessor;
    QColor operatorColor;
    QColor punctuation;
};

class ThemeManager : public QObject {
    Q_OBJECT

public:
    explicit ThemeManager(QObject* parent = nullptr);

    void registerBuiltinThemes();
    bool applyTheme(const QString& themeId);
    QString currentThemeId() const;
    const ThemePalette& palette() const;
    QStringList availableThemeIds() const;
    QString stylesheet() const;

Q_SIGNALS:
    void themeChanged(const QString& themeId);

private:
    ThemePalette buildDark() const;
    ThemePalette buildLight() const;
    QString loadTemplate(const QString& themeId) const;
    QString renderStylesheet(const ThemePalette& palette) const;
    static QString colorToHex(const QColor& color);

    QHash<QString, ThemePalette> m_themes;
    ThemePalette m_current;
    QString m_stylesheet;
};

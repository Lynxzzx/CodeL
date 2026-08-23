#include "core/ThemeManager.h"

#include <QFile>
#include <QTextStream>

ThemeManager::ThemeManager(QObject* parent)
    : QObject(parent)
{
    registerBuiltinThemes();
    m_current = m_themes.value(QStringLiteral("dark"));
}

void ThemeManager::registerBuiltinThemes()
{
    m_themes.insert(QStringLiteral("dark"), buildDark());
    m_themes.insert(QStringLiteral("light"), buildLight());
}

bool ThemeManager::applyTheme(const QString& themeId)
{
    if (!m_themes.contains(themeId)) {
        return false;
    }

    m_current = m_themes.value(themeId);
    m_stylesheet = renderStylesheet(m_current);
    Q_EMIT themeChanged(m_current.id);
    return true;
}

QString ThemeManager::currentThemeId() const
{
    return m_current.id;
}

const ThemePalette& ThemeManager::palette() const
{
    return m_current;
}

QStringList ThemeManager::availableThemeIds() const
{
    return m_themes.keys();
}

QString ThemeManager::stylesheet() const
{
    return m_stylesheet;
}

ThemePalette ThemeManager::buildDark() const
{
    ThemePalette p;
    p.id = QStringLiteral("dark");
    p.displayName = QStringLiteral("Dark");
    p.background = QColor(QStringLiteral("#0D1117"));
    p.sidebar = QColor(QStringLiteral("#11161D"));
    p.editor = QColor(QStringLiteral("#0B0F14"));
    p.elevated = QColor(QStringLiteral("#161D26"));
    p.border = QColor(QStringLiteral("#252D38"));
    p.text = QColor(QStringLiteral("#E6EDF3"));
    p.textSecondary = QColor(QStringLiteral("#8B949E"));
    p.accent = QColor(QStringLiteral("#7C5CFF"));
    p.accentHover = QColor(QStringLiteral("#9178FF"));
    p.accentMuted = QColor(124, 92, 255, 48);
    p.inputBg = QColor(QStringLiteral("#121821"));
    p.currentLine = QColor(QStringLiteral("#111820"));
    p.selection = QColor(124, 92, 255, 90);
    p.lineNumber = QColor(QStringLiteral("#4B5563"));
    p.lineNumberCurrent = QColor(QStringLiteral("#C4B5FD"));
    p.findMatch = QColor(124, 92, 255, 55);
    p.findCurrent = QColor(124, 92, 255, 120);
    p.scrollbar = QColor(QStringLiteral("#2A3340"));
    p.scrollbarHover = QColor(QStringLiteral("#3B4654"));
    p.keyword = QColor(QStringLiteral("#C4B5FD"));
    p.type = QColor(QStringLiteral("#7DD3FC"));
    p.string = QColor(QStringLiteral("#86EFAC"));
    p.comment = QColor(QStringLiteral("#6B7280"));
    p.number = QColor(QStringLiteral("#FDBA74"));
    p.function = QColor(QStringLiteral("#93C5FD"));
    p.preprocessor = QColor(QStringLiteral("#F0ABFC"));
    p.operatorColor = QColor(QStringLiteral("#8B949E"));
    p.punctuation = QColor(QStringLiteral("#8B949E"));
    return p;
}

ThemePalette ThemeManager::buildLight() const
{
    ThemePalette p;
    p.id = QStringLiteral("light");
    p.displayName = QStringLiteral("Light");
    p.background = QColor(QStringLiteral("#F4F6F8"));
    p.sidebar = QColor(QStringLiteral("#EEF1F5"));
    p.editor = QColor(QStringLiteral("#FFFFFF"));
    p.elevated = QColor(QStringLiteral("#FFFFFF"));
    p.border = QColor(QStringLiteral("#D8DEE6"));
    p.text = QColor(QStringLiteral("#1F2328"));
    p.textSecondary = QColor(QStringLiteral("#656D76"));
    p.accent = QColor(QStringLiteral("#6D4CFF"));
    p.accentHover = QColor(QStringLiteral("#5B3EE6"));
    p.accentMuted = QColor(109, 76, 255, 36);
    p.inputBg = QColor(QStringLiteral("#F7F8FA"));
    p.currentLine = QColor(QStringLiteral("#F3F5F8"));
    p.selection = QColor(109, 76, 255, 70);
    p.lineNumber = QColor(QStringLiteral("#8B949E"));
    p.lineNumberCurrent = QColor(QStringLiteral("#5B3EE6"));
    p.findMatch = QColor(109, 76, 255, 40);
    p.findCurrent = QColor(109, 76, 255, 90);
    p.scrollbar = QColor(QStringLiteral("#C5CDD6"));
    p.scrollbarHover = QColor(QStringLiteral("#9AA5B1"));
    p.keyword = QColor(QStringLiteral("#6D28D9"));
    p.type = QColor(QStringLiteral("#0369A1"));
    p.string = QColor(QStringLiteral("#157F3D"));
    p.comment = QColor(QStringLiteral("#6B7280"));
    p.number = QColor(QStringLiteral("#C2410C"));
    p.function = QColor(QStringLiteral("#1D4ED8"));
    p.preprocessor = QColor(QStringLiteral("#A21CAF"));
    p.operatorColor = QColor(QStringLiteral("#656D76"));
    p.punctuation = QColor(QStringLiteral("#656D76"));
    return p;
}

QString ThemeManager::loadTemplate(const QString& themeId) const
{
    const QString path = QStringLiteral(":/themes/%1.qss").arg(themeId);
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

QString ThemeManager::renderStylesheet(const ThemePalette& palette) const
{
    QString qss = loadTemplate(palette.id);
    if (qss.isEmpty()) {
        qss = loadTemplate(QStringLiteral("dark"));
    }

    qss.replace(QStringLiteral("{{bg}}"), colorToHex(palette.background));
    qss.replace(QStringLiteral("{{sidebar}}"), colorToHex(palette.sidebar));
    qss.replace(QStringLiteral("{{editor}}"), colorToHex(palette.editor));
    qss.replace(QStringLiteral("{{elevated}}"), colorToHex(palette.elevated));
    qss.replace(QStringLiteral("{{border}}"), colorToHex(palette.border));
    qss.replace(QStringLiteral("{{text}}"), colorToHex(palette.text));
    qss.replace(QStringLiteral("{{textSecondary}}"), colorToHex(palette.textSecondary));
    qss.replace(QStringLiteral("{{accent}}"), colorToHex(palette.accent));
    qss.replace(QStringLiteral("{{accentHover}}"), colorToHex(palette.accentHover));
    qss.replace(QStringLiteral("{{accentMuted}}"), colorToHex(palette.accentMuted));
    qss.replace(QStringLiteral("{{inputBg}}"), colorToHex(palette.inputBg));
    qss.replace(QStringLiteral("{{selection}}"), colorToHex(palette.selection));
    qss.replace(QStringLiteral("{{scrollbar}}"), colorToHex(palette.scrollbar));
    qss.replace(QStringLiteral("{{scrollbarHover}}"), colorToHex(palette.scrollbarHover));
    return qss;
}

QString ThemeManager::colorToHex(const QColor& color)
{
    if (color.alpha() < 255) {
        return QStringLiteral("rgba(%1, %2, %3, %4)")
            .arg(color.red())
            .arg(color.green())
            .arg(color.blue())
            .arg(color.alphaF(), 0, 'f', 3);
    }
    return color.name(QColor::HexRgb);
}

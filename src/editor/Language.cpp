#include "editor/Language.h"

#include <QFileInfo>
#include <QHash>

QString languageDisplayName(Language language)
{
    switch (language) {
    case Language::Cpp:
        return QStringLiteral("C++");
    case Language::C:
        return QStringLiteral("C");
    case Language::Python:
        return QStringLiteral("Python");
    case Language::JavaScript:
        return QStringLiteral("JavaScript");
    case Language::Html:
        return QStringLiteral("HTML");
    case Language::Css:
        return QStringLiteral("CSS");
    case Language::Json:
        return QStringLiteral("JSON");
    case Language::Markdown:
        return QStringLiteral("Markdown");
    case Language::PlainText:
    default:
        return QStringLiteral("Plain Text");
    }
}

QString languageId(Language language)
{
    switch (language) {
    case Language::Cpp:
        return QStringLiteral("cpp");
    case Language::C:
        return QStringLiteral("c");
    case Language::Python:
        return QStringLiteral("python");
    case Language::JavaScript:
        return QStringLiteral("javascript");
    case Language::Html:
        return QStringLiteral("html");
    case Language::Css:
        return QStringLiteral("css");
    case Language::Json:
        return QStringLiteral("json");
    case Language::Markdown:
        return QStringLiteral("markdown");
    case Language::PlainText:
    default:
        return QStringLiteral("plaintext");
    }
}

Language detectLanguage(const QString& filePath)
{
    const QString ext = QFileInfo(filePath).suffix().toLower();
    static const QHash<QString, Language> map = {
        {QStringLiteral("cpp"), Language::Cpp},
        {QStringLiteral("cxx"), Language::Cpp},
        {QStringLiteral("cc"), Language::Cpp},
        {QStringLiteral("hpp"), Language::Cpp},
        {QStringLiteral("hxx"), Language::Cpp},
        {QStringLiteral("hh"), Language::Cpp},
        {QStringLiteral("h"), Language::Cpp},
        {QStringLiteral("c"), Language::C},
        {QStringLiteral("py"), Language::Python},
        {QStringLiteral("pyw"), Language::Python},
        {QStringLiteral("js"), Language::JavaScript},
        {QStringLiteral("mjs"), Language::JavaScript},
        {QStringLiteral("cjs"), Language::JavaScript},
        {QStringLiteral("html"), Language::Html},
        {QStringLiteral("htm"), Language::Html},
        {QStringLiteral("css"), Language::Css},
        {QStringLiteral("json"), Language::Json},
        {QStringLiteral("md"), Language::Markdown},
        {QStringLiteral("markdown"), Language::Markdown},
        {QStringLiteral("txt"), Language::PlainText},
    };

    return map.value(ext, Language::PlainText);
}

#pragma once

#include <QString>

enum class Language {
    PlainText,
    Cpp,
    C,
    Python,
    JavaScript,
    Html,
    Css,
    Json,
    Markdown
};

QString languageDisplayName(Language language);
QString languageId(Language language);
Language detectLanguage(const QString& filePath);

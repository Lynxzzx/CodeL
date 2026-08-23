#pragma once

#include "core/ThemeManager.h"
#include "editor/Language.h"

#include <QRegularExpression>
#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QVector>

class SyntaxHighlighter : public QSyntaxHighlighter {
    Q_OBJECT

public:
    explicit SyntaxHighlighter(QTextDocument* parent = nullptr);

    void setLanguage(Language language);
    Language language() const;
    void applyTheme(const ThemePalette& palette);

protected:
    void highlightBlock(const QString& text) override;

private:
    struct Rule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };

    void rebuildRules();
    void addRule(const QString& pattern, const QTextCharFormat& format);
    void addKeywordRule(const QStringList& words, const QTextCharFormat& format);
    void highlightCFamily(const QString& text);
    void highlightPython(const QString& text);
    void highlightHtml(const QString& text);
    void highlightMarkdown(const QString& text);
    void applyRules(const QString& text);

    Language m_language = Language::PlainText;
    ThemePalette m_palette;
    QVector<Rule> m_rules;

    QTextCharFormat m_keyword;
    QTextCharFormat m_type;
    QTextCharFormat m_string;
    QTextCharFormat m_comment;
    QTextCharFormat m_number;
    QTextCharFormat m_function;
    QTextCharFormat m_preprocessor;
    QTextCharFormat m_operator;
};


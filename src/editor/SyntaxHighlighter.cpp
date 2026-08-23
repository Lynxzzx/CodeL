#include "editor/SyntaxHighlighter.h"

namespace {

QTextCharFormat makeFormat(const QColor& color, bool bold = false, bool italic = false)
{
    QTextCharFormat format;
    format.setForeground(color);
    if (bold) {
        format.setFontWeight(QFont::DemiBold);
    }
    if (italic) {
        format.setFontItalic(true);
    }
    return format;
}

QString keywordPattern(const QStringList& words)
{
    return QStringLiteral("\\b(?:") + words.join(QLatin1Char('|')) + QStringLiteral(")\\b");
}

} // namespace

SyntaxHighlighter::SyntaxHighlighter(QTextDocument* parent)
    : QSyntaxHighlighter(parent)
{
}

void SyntaxHighlighter::setLanguage(Language language)
{
    if (m_language == language) {
        return;
    }
    m_language = language;
    rebuildRules();
    rehighlight();
}

Language SyntaxHighlighter::language() const
{
    return m_language;
}

void SyntaxHighlighter::applyTheme(const ThemePalette& palette)
{
    m_palette = palette;
    m_keyword = makeFormat(palette.keyword, true);
    m_type = makeFormat(palette.type);
    m_string = makeFormat(palette.string);
    m_comment = makeFormat(palette.comment, false, true);
    m_number = makeFormat(palette.number);
    m_function = makeFormat(palette.function);
    m_preprocessor = makeFormat(palette.preprocessor);
    m_operator = makeFormat(palette.operatorColor);
    rebuildRules();
    rehighlight();
}

void SyntaxHighlighter::highlightBlock(const QString& text)
{
    if (m_language == Language::PlainText) {
        setCurrentBlockState(0);
        return;
    }

    applyRules(text);

    switch (m_language) {
    case Language::Cpp:
    case Language::C:
    case Language::JavaScript:
    case Language::Css:
        highlightCFamily(text);
        break;
    case Language::Python:
        highlightPython(text);
        break;
    case Language::Html:
        highlightHtml(text);
        break;
    case Language::Markdown:
        highlightMarkdown(text);
        break;
    default:
        setCurrentBlockState(0);
        break;
    }
}

void SyntaxHighlighter::rebuildRules()
{
    m_rules.clear();

    switch (m_language) {
    case Language::Cpp:
        addKeywordRule({
            QStringLiteral("alignas"), QStringLiteral("alignof"), QStringLiteral("and"),
            QStringLiteral("and_eq"), QStringLiteral("asm"), QStringLiteral("auto"),
            QStringLiteral("bitand"), QStringLiteral("bitor"), QStringLiteral("bool"),
            QStringLiteral("break"), QStringLiteral("case"), QStringLiteral("catch"),
            QStringLiteral("char"), QStringLiteral("char8_t"), QStringLiteral("char16_t"),
            QStringLiteral("char32_t"), QStringLiteral("class"), QStringLiteral("compl"),
            QStringLiteral("concept"), QStringLiteral("const"), QStringLiteral("consteval"),
            QStringLiteral("constexpr"), QStringLiteral("constinit"), QStringLiteral("const_cast"),
            QStringLiteral("continue"), QStringLiteral("co_await"), QStringLiteral("co_return"),
            QStringLiteral("co_yield"), QStringLiteral("decltype"), QStringLiteral("default"),
            QStringLiteral("delete"), QStringLiteral("do"), QStringLiteral("double"),
            QStringLiteral("dynamic_cast"), QStringLiteral("else"), QStringLiteral("enum"),
            QStringLiteral("explicit"), QStringLiteral("export"), QStringLiteral("extern"),
            QStringLiteral("false"), QStringLiteral("float"), QStringLiteral("for"),
            QStringLiteral("friend"), QStringLiteral("goto"), QStringLiteral("if"),
            QStringLiteral("inline"), QStringLiteral("int"), QStringLiteral("long"),
            QStringLiteral("mutable"), QStringLiteral("namespace"), QStringLiteral("new"),
            QStringLiteral("noexcept"), QStringLiteral("not"), QStringLiteral("not_eq"),
            QStringLiteral("nullptr"), QStringLiteral("operator"), QStringLiteral("or"),
            QStringLiteral("or_eq"), QStringLiteral("private"), QStringLiteral("protected"),
            QStringLiteral("public"), QStringLiteral("register"), QStringLiteral("reinterpret_cast"),
            QStringLiteral("requires"), QStringLiteral("return"), QStringLiteral("short"),
            QStringLiteral("signed"), QStringLiteral("sizeof"), QStringLiteral("static"),
            QStringLiteral("static_assert"), QStringLiteral("static_cast"), QStringLiteral("struct"),
            QStringLiteral("switch"), QStringLiteral("template"), QStringLiteral("this"),
            QStringLiteral("thread_local"), QStringLiteral("throw"), QStringLiteral("true"),
            QStringLiteral("try"), QStringLiteral("typedef"), QStringLiteral("typeid"),
            QStringLiteral("typename"), QStringLiteral("union"), QStringLiteral("unsigned"),
            QStringLiteral("using"), QStringLiteral("virtual"), QStringLiteral("void"),
            QStringLiteral("volatile"), QStringLiteral("wchar_t"), QStringLiteral("while"),
            QStringLiteral("xor"), QStringLiteral("xor_eq")
        }, m_keyword);
        addKeywordRule({
            QStringLiteral("std"), QStringLiteral("string"), QStringLiteral("wstring"),
            QStringLiteral("u16string"), QStringLiteral("u32string"), QStringLiteral("vector"),
            QStringLiteral("map"), QStringLiteral("unordered_map"), QStringLiteral("set"),
            QStringLiteral("optional"), QStringLiteral("variant"), QStringLiteral("unique_ptr"),
            QStringLiteral("shared_ptr"), QStringLiteral("weak_ptr"), QStringLiteral("size_t"),
            QStringLiteral("int8_t"), QStringLiteral("int16_t"), QStringLiteral("int32_t"),
            QStringLiteral("int64_t"), QStringLiteral("uint8_t"), QStringLiteral("uint16_t"),
            QStringLiteral("uint32_t"), QStringLiteral("uint64_t"), QStringLiteral("QString"),
            QStringLiteral("QObject"), QStringLiteral("QWidget")
        }, m_type);
        addRule(QStringLiteral("\\b[A-Za-z_][A-Za-z0-9_]*(?=\\s*\\()"), m_function);
        addRule(QStringLiteral("^\\s*#\\s*\\w+"), m_preprocessor);
        addRule(QStringLiteral("\\b(?:0x[0-9A-Fa-f]+|0b[01]+|\\d+(?:\\.\\d+)?(?:[eE][+-]?\\d+)?)[uUlLfF]*\\b"), m_number);
        addRule(QStringLiteral(R"("[^"\\]*(?:\\.[^"\\]*)*")"), m_string);
        addRule(QStringLiteral(R"('[^'\\]*(?:\\.[^'\\]*)*')"), m_string);
        addRule(QStringLiteral("//[^\n]*"), m_comment);
        break;

    case Language::C:
        addKeywordRule({
            QStringLiteral("auto"), QStringLiteral("break"), QStringLiteral("case"),
            QStringLiteral("char"), QStringLiteral("const"), QStringLiteral("continue"),
            QStringLiteral("default"), QStringLiteral("do"), QStringLiteral("double"),
            QStringLiteral("else"), QStringLiteral("enum"), QStringLiteral("extern"),
            QStringLiteral("float"), QStringLiteral("for"), QStringLiteral("goto"),
            QStringLiteral("if"), QStringLiteral("inline"), QStringLiteral("int"),
            QStringLiteral("long"), QStringLiteral("register"), QStringLiteral("restrict"),
            QStringLiteral("return"), QStringLiteral("short"), QStringLiteral("signed"),
            QStringLiteral("sizeof"), QStringLiteral("static"), QStringLiteral("struct"),
            QStringLiteral("switch"), QStringLiteral("typedef"), QStringLiteral("union"),
            QStringLiteral("unsigned"), QStringLiteral("void"), QStringLiteral("volatile"),
            QStringLiteral("while"), QStringLiteral("_Bool"), QStringLiteral("_Complex"),
            QStringLiteral("bool"), QStringLiteral("true"), QStringLiteral("false"),
            QStringLiteral("nullptr")
        }, m_keyword);
        addKeywordRule({
            QStringLiteral("size_t"), QStringLiteral("ptrdiff_t"), QStringLiteral("int8_t"),
            QStringLiteral("int16_t"), QStringLiteral("int32_t"), QStringLiteral("int64_t"),
            QStringLiteral("uint8_t"), QStringLiteral("uint16_t"), QStringLiteral("uint32_t"),
            QStringLiteral("uint64_t"), QStringLiteral("FILE")
        }, m_type);
        addRule(QStringLiteral("\\b[A-Za-z_][A-Za-z0-9_]*(?=\\s*\\()"), m_function);
        addRule(QStringLiteral("^\\s*#\\s*\\w+"), m_preprocessor);
        addRule(QStringLiteral("\\b(?:0x[0-9A-Fa-f]+|0b[01]+|\\d+(?:\\.\\d+)?(?:[eE][+-]?\\d+)?)[uUlLfF]*\\b"), m_number);
        addRule(QStringLiteral(R"("[^"\\]*(?:\\.[^"\\]*)*")"), m_string);
        addRule(QStringLiteral(R"('[^'\\]*(?:\\.[^'\\]*)*')"), m_string);
        addRule(QStringLiteral("//[^\n]*"), m_comment);
        break;

    case Language::Python:
        addKeywordRule({
            QStringLiteral("False"), QStringLiteral("None"), QStringLiteral("True"),
            QStringLiteral("and"), QStringLiteral("as"), QStringLiteral("assert"),
            QStringLiteral("async"), QStringLiteral("await"), QStringLiteral("break"),
            QStringLiteral("class"), QStringLiteral("continue"), QStringLiteral("def"),
            QStringLiteral("del"), QStringLiteral("elif"), QStringLiteral("else"),
            QStringLiteral("except"), QStringLiteral("finally"), QStringLiteral("for"),
            QStringLiteral("from"), QStringLiteral("global"), QStringLiteral("if"),
            QStringLiteral("import"), QStringLiteral("in"), QStringLiteral("is"),
            QStringLiteral("lambda"), QStringLiteral("match"), QStringLiteral("case"),
            QStringLiteral("nonlocal"), QStringLiteral("not"), QStringLiteral("or"),
            QStringLiteral("pass"), QStringLiteral("raise"), QStringLiteral("return"),
            QStringLiteral("try"), QStringLiteral("while"), QStringLiteral("with"),
            QStringLiteral("yield")
        }, m_keyword);
        addKeywordRule({
            QStringLiteral("int"), QStringLiteral("str"), QStringLiteral("float"),
            QStringLiteral("bool"), QStringLiteral("list"), QStringLiteral("dict"),
            QStringLiteral("set"), QStringLiteral("tuple"), QStringLiteral("bytes"),
            QStringLiteral("object"), QStringLiteral("type"), QStringLiteral("self"),
            QStringLiteral("cls")
        }, m_type);
        addRule(QStringLiteral("\\b[A-Za-z_][A-Za-z0-9_]*(?=\\s*\\()"), m_function);
        addRule(QStringLiteral("\\b\\d+(?:\\.\\d+)?(?:[eE][+-]?\\d+)?\\b"), m_number);
        addRule(QStringLiteral("#[^\n]*"), m_comment);
        addRule(QStringLiteral(R"(r?b?f?"""[^"]*""")"), m_string);
        addRule(QStringLiteral(R"(r?b?f?'''[^']*''')"), m_string);
        addRule(QStringLiteral(R"(r?b?f?"[^"\\]*(?:\\.[^"\\]*)*")"), m_string);
        addRule(QStringLiteral(R"(r?b?f?'[^'\\]*(?:\\.[^'\\]*)*')"), m_string);
        break;

    case Language::JavaScript:
        addKeywordRule({
            QStringLiteral("break"), QStringLiteral("case"), QStringLiteral("catch"),
            QStringLiteral("class"), QStringLiteral("const"), QStringLiteral("continue"),
            QStringLiteral("debugger"), QStringLiteral("default"), QStringLiteral("delete"),
            QStringLiteral("do"), QStringLiteral("else"), QStringLiteral("export"),
            QStringLiteral("extends"), QStringLiteral("false"), QStringLiteral("finally"),
            QStringLiteral("for"), QStringLiteral("function"), QStringLiteral("if"),
            QStringLiteral("import"), QStringLiteral("in"), QStringLiteral("instanceof"),
            QStringLiteral("let"), QStringLiteral("new"), QStringLiteral("null"),
            QStringLiteral("return"), QStringLiteral("static"), QStringLiteral("super"),
            QStringLiteral("switch"), QStringLiteral("this"), QStringLiteral("throw"),
            QStringLiteral("true"), QStringLiteral("try"), QStringLiteral("typeof"),
            QStringLiteral("var"), QStringLiteral("void"), QStringLiteral("while"),
            QStringLiteral("with"), QStringLiteral("yield"), QStringLiteral("async"),
            QStringLiteral("await"), QStringLiteral("of"), QStringLiteral("from")
        }, m_keyword);
        addKeywordRule({
            QStringLiteral("undefined"), QStringLiteral("NaN"), QStringLiteral("Infinity"),
            QStringLiteral("Array"), QStringLiteral("Object"), QStringLiteral("String"),
            QStringLiteral("Number"), QStringLiteral("Boolean"), QStringLiteral("Promise"),
            QStringLiteral("Map"), QStringLiteral("Set"), QStringLiteral("Date")
        }, m_type);
        addRule(QStringLiteral("\\b[A-Za-z_$][A-Za-z0-9_$]*(?=\\s*\\()"), m_function);
        addRule(QStringLiteral("\\b(?:0x[0-9A-Fa-f]+|\\d+(?:\\.\\d+)?(?:[eE][+-]?\\d+)?)\\b"), m_number);
        addRule(QStringLiteral(R"(`[^`\\]*(?:\\.[^`\\]*)*`)"), m_string);
        addRule(QStringLiteral(R"("[^"\\]*(?:\\.[^"\\]*)*")"), m_string);
        addRule(QStringLiteral(R"('[^'\\]*(?:\\.[^'\\]*)*')"), m_string);
        addRule(QStringLiteral("//[^\n]*"), m_comment);
        break;

    case Language::Html:
        addRule(QStringLiteral("</?[A-Za-z][A-Za-z0-9-]*"), m_keyword);
        addRule(QStringLiteral("[A-Za-z_:][A-Za-z0-9:_.-]*(?=\\s*=)"), m_type);
        addRule(QStringLiteral(R"("[^"]*")"), m_string);
        addRule(QStringLiteral(R"('[^']*')"), m_string);
        addRule(QStringLiteral("&[A-Za-z0-9#]+;"), m_number);
        break;

    case Language::Css:
        addRule(QStringLiteral("[.#]?[A-Za-z_-][A-Za-z0-9_-]*(?=\\s*[{,])"), m_function);
        addRule(QStringLiteral("\\b[A-Za-z-]+(?=\\s*:)"), m_keyword);
        addRule(QStringLiteral("#[0-9A-Fa-f]{3,8}\\b"), m_number);
        addRule(QStringLiteral("\\b\\d+(?:\\.\\d+)?(?:px|em|rem|%|vh|vw|s|ms)?\\b"), m_number);
        addRule(QStringLiteral(R"("[^"]*")"), m_string);
        addRule(QStringLiteral(R"('[^']*')"), m_string);
        addRule(QStringLiteral("//[^\n]*"), m_comment);
        break;

    case Language::Json:
        addRule(QStringLiteral(R"("(?:\\.|[^"\\])*"(?=\s*:))"), m_keyword);
        addRule(QStringLiteral(R"("(?:\\.|[^"\\])*")"), m_string);
        addRule(QStringLiteral("\\b(?:true|false|null)\\b"), m_type);
        addRule(QStringLiteral("-?\\b\\d+(?:\\.\\d+)?(?:[eE][+-]?\\d+)?\\b"), m_number);
        break;

    case Language::Markdown:
        addRule(QStringLiteral("^#{1,6}\\s+.*"), m_keyword);
        addRule(QStringLiteral("\\*\\*[^*]+\\*\\*"), m_function);
        addRule(QStringLiteral("__[^_]+__"), m_function);
        addRule(QStringLiteral("`[^`]+`"), m_string);
        addRule(QStringLiteral("\\[[^\\]]+\\]\\([^\\)]+\\)"), m_type);
        addRule(QStringLiteral("^\\s*[-*+]\\s+"), m_preprocessor);
        addRule(QStringLiteral("^```.*"), m_comment);
        break;

    case Language::PlainText:
    default:
        break;
    }
}

void SyntaxHighlighter::addRule(const QString& pattern, const QTextCharFormat& format)
{
    Rule rule;
    rule.pattern = QRegularExpression(pattern);
    rule.format = format;
    m_rules.append(rule);
}

void SyntaxHighlighter::addKeywordRule(const QStringList& words, const QTextCharFormat& format)
{
    addRule(keywordPattern(words), format);
}

void SyntaxHighlighter::applyRules(const QString& text)
{
    for (const Rule& rule : m_rules) {
        if (!rule.pattern.isValid()) {
            continue;
        }
        QRegularExpressionMatchIterator it = rule.pattern.globalMatch(text);
        while (it.hasNext()) {
            const QRegularExpressionMatch match = it.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }
}

void SyntaxHighlighter::highlightCFamily(const QString& text)
{
    const int prev = previousBlockState();
    int start = 0;
    bool inComment = (prev == 1);

    if (inComment) {
        const int end = text.indexOf(QStringLiteral("*/"));
        if (end == -1) {
            setFormat(0, text.size(), m_comment);
            setCurrentBlockState(1);
            return;
        }
        setFormat(0, end + 2, m_comment);
        start = end + 2;
        inComment = false;
    }

    int i = start;
    while (i < text.size()) {
        const int open = text.indexOf(QStringLiteral("/*"), i);
        if (open == -1) {
            break;
        }
        // Ignore if this looks like it sits after a line comment start on the same segment.
        const int lineComment = text.indexOf(QStringLiteral("//"), i);
        if (lineComment != -1 && lineComment < open) {
            break;
        }
        const int end = text.indexOf(QStringLiteral("*/"), open + 2);
        if (end == -1) {
            setFormat(open, text.size() - open, m_comment);
            setCurrentBlockState(1);
            return;
        }
        setFormat(open, end + 2 - open, m_comment);
        i = end + 2;
    }

    setCurrentBlockState(0);
}

void SyntaxHighlighter::highlightPython(const QString& text)
{
    int state = previousBlockState();
    if (state < 1) {
        state = 0;
    }

    const QString tripleDouble = QStringLiteral("\"\"\"");
    const QString tripleSingle = QStringLiteral("'''");

    int i = 0;
    if (state == 1 || state == 2) {
        const QString marker = (state == 1) ? tripleDouble : tripleSingle;
        const int end = text.indexOf(marker);
        if (end == -1) {
            setFormat(0, text.size(), m_string);
            setCurrentBlockState(state);
            return;
        }
        setFormat(0, end + 3, m_string);
        i = end + 3;
        state = 0;
    }

    while (i < text.size()) {
        const int d = text.indexOf(tripleDouble, i);
        const int s = text.indexOf(tripleSingle, i);
        int next = -1;
        int nextState = 0;
        if (d != -1 && (s == -1 || d < s)) {
            next = d;
            nextState = 1;
        } else if (s != -1) {
            next = s;
            nextState = 2;
        }
        if (next == -1) {
            break;
        }
        const int hash = text.indexOf(QLatin1Char('#'), i);
        if (hash != -1 && hash < next) {
            break;
        }
        const int end = text.indexOf(nextState == 1 ? tripleDouble : tripleSingle, next + 3);
        if (end == -1) {
            setFormat(next, text.size() - next, m_string);
            setCurrentBlockState(nextState);
            return;
        }
        setFormat(next, end + 3 - next, m_string);
        i = end + 3;
    }

    setCurrentBlockState(0);
}

void SyntaxHighlighter::highlightHtml(const QString& text)
{
    if (previousBlockState() == 1) {
        const int end = text.indexOf(QStringLiteral("-->"));
        if (end == -1) {
            setFormat(0, text.size(), m_comment);
            setCurrentBlockState(1);
            return;
        }
        setFormat(0, end + 3, m_comment);
        setCurrentBlockState(0);
    }

    int i = 0;
    while (i < text.size()) {
        const int open = text.indexOf(QStringLiteral("<!--"), i);
        if (open == -1) {
            break;
        }
        const int end = text.indexOf(QStringLiteral("-->"), open + 4);
        if (end == -1) {
            setFormat(open, text.size() - open, m_comment);
            setCurrentBlockState(1);
            return;
        }
        setFormat(open, end + 3 - open, m_comment);
        i = end + 3;
    }

    if (currentBlockState() != 1) {
        setCurrentBlockState(0);
    }
}

void SyntaxHighlighter::highlightMarkdown(const QString& text)
{
    Q_UNUSED(text);
    setCurrentBlockState(0);
}

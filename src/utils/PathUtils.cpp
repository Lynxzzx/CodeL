#include "utils/PathUtils.h"

#include <QDir>
#include <QFileInfo>

namespace PathUtils {

QString fileName(const QString& path)
{
    return QFileInfo(path).fileName();
}

QString absolutePath(const QString& path)
{
    return QFileInfo(path).absoluteFilePath();
}

QString nativePath(const QString& path)
{
    return QDir::toNativeSeparators(path);
}

QString parentDir(const QString& path)
{
    return QFileInfo(path).absolutePath();
}

bool isExistingFile(const QString& path)
{
    const QFileInfo info(path);
    return info.exists() && info.isFile();
}

bool isExistingDir(const QString& path)
{
    const QFileInfo info(path);
    return info.exists() && info.isDir();
}

QStringList supportedOpenFilters()
{
    return {
        QStringLiteral("Supported files (*.cpp *.cxx *.cc *.c *.h *.hpp *.hxx *.hh *.py *.pyw "
                       "*.js *.mjs *.cjs *.html *.htm *.css *.json *.md *.markdown *.txt)"),
        QStringLiteral("C/C++ (*.cpp *.cxx *.cc *.c *.h *.hpp *.hxx *.hh)"),
        QStringLiteral("Python (*.py *.pyw)"),
        QStringLiteral("JavaScript (*.js *.mjs *.cjs)"),
        QStringLiteral("Web (*.html *.htm *.css)"),
        QStringLiteral("JSON (*.json)"),
        QStringLiteral("Markdown (*.md *.markdown)"),
        QStringLiteral("Text (*.txt)"),
        QStringLiteral("All files (*)")
    };
}

} // namespace PathUtils

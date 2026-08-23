#pragma once

#include <QString>
#include <QStringList>

namespace PathUtils {

QString fileName(const QString& path);
QString absolutePath(const QString& path);
QString nativePath(const QString& path);
QString parentDir(const QString& path);
bool isExistingFile(const QString& path);
bool isExistingDir(const QString& path);
QStringList supportedOpenFilters();

} // namespace PathUtils

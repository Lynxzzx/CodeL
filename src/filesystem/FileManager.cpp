#include "filesystem/FileManager.h"

#include <QDir>
#include <QFile>
#include <QFileDevice>
#include <QFileInfo>

namespace {

QString joinReason(const QString& action, const QString& reason)
{
    if (reason.isEmpty()) {
        return action;
    }
    return action + QLatin1Char('\n') + reason;
}

} // namespace

bool FileManager::looksBinary(const QByteArray& data)
{
    const int sample = qMin(data.size(), 8192);
    if (sample == 0) {
        return false;
    }
    int nulls = 0;
    for (int i = 0; i < sample; ++i) {
        if (data.at(i) == '\0') {
            ++nulls;
            if (nulls >= 1) {
                return true;
            }
        }
    }
    return false;
}

QString FileManager::fileErrorString(int errorCode, const QString& path)
{
    switch (static_cast<QFileDevice::FileError>(errorCode)) {
    case QFileDevice::PermissionsError:
        return QStringLiteral("Permission denied: %1").arg(path);
    case QFileDevice::ResourceError:
        return QStringLiteral("Not enough resources to access: %1").arg(path);
    case QFileDevice::OpenError:
        return QStringLiteral("Could not open: %1").arg(path);
    case QFileDevice::AbortError:
        return QStringLiteral("The operation was aborted: %1").arg(path);
    case QFileDevice::TimeOutError:
        return QStringLiteral("The operation timed out: %1").arg(path);
    case QFileDevice::UnspecifiedError:
        return QStringLiteral("An unknown I/O error occurred: %1").arg(path);
    case QFileDevice::RemoveError:
        return QStringLiteral("Could not remove: %1").arg(path);
    case QFileDevice::RenameError:
        return QStringLiteral("Could not rename: %1").arg(path);
    case QFileDevice::PositionError:
        return QStringLiteral("Could not seek in file: %1").arg(path);
    case QFileDevice::ResizeError:
        return QStringLiteral("Could not resize: %1").arg(path);
    case QFileDevice::CopyError:
        return QStringLiteral("Could not copy: %1").arg(path);
    case QFileDevice::FatalError:
        return QStringLiteral("A fatal I/O error occurred: %1").arg(path);
    case QFileDevice::NoError:
    default:
        return {};
    }
}

QString FileManager::describeIoError(const QString& fallback, const QString& details)
{
    return joinReason(fallback, details);
}

FileManager::Result FileManager::readTextFile(const QString& path)
{
    Result result;
    QFile file(path);
    if (!file.exists()) {
        result.error = describeIoError(QStringLiteral("Could not open file."),
                                       QStringLiteral("The file does not exist: %1").arg(path));
        return result;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        result.error = describeIoError(QStringLiteral("Could not open file."),
                                       fileErrorString(file.error(), path));
        return result;
    }

    const QByteArray data = file.readAll();
    if (file.error() != QFileDevice::NoError) {
        result.error = describeIoError(QStringLiteral("Could not open file."),
                                       fileErrorString(file.error(), path));
        return result;
    }

    if (looksBinary(data)) {
        result.error = describeIoError(
            QStringLiteral("Could not open file."),
            QStringLiteral("The file appears to be binary and cannot be opened as text."));
        return result;
    }

    QByteArray textData = data;
    if (textData.startsWith("\xEF\xBB\xBF")) {
        textData = textData.mid(3);
    }

    result.text = QString::fromUtf8(textData);
    result.ok = true;
    return result;
}

FileManager::Result FileManager::writeTextFile(const QString& path, const QString& text)
{
    Result result;
    QFileInfo info(path);
    QDir dir = info.dir();
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        result.error = describeIoError(QStringLiteral("Could not save file."),
                                       QStringLiteral("The destination folder could not be created."));
        return result;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        result.error = describeIoError(QStringLiteral("Could not save file."),
                                       fileErrorString(file.error(), path));
        return result;
    }

    const QByteArray data = text.toUtf8();
    if (file.write(data) != data.size()) {
        result.error = describeIoError(QStringLiteral("Could not save file."),
                                       fileErrorString(file.error(), path));
        return result;
    }

    result.ok = true;
    return result;
}

FileManager::Result FileManager::createFile(const QString& path)
{
    Result result;
    QFileInfo info(path);
    if (info.exists()) {
        result.error = describeIoError(QStringLiteral("Could not create file."),
                                       QStringLiteral("A file or folder with this name already exists."));
        return result;
    }

    QDir dir = info.dir();
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        result.error = describeIoError(QStringLiteral("Could not create file."),
                                       QStringLiteral("The destination folder could not be created."));
        return result;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::NewOnly)) {
        result.error = describeIoError(QStringLiteral("Could not create file."),
                                       fileErrorString(file.error(), path));
        return result;
    }

    result.ok = true;
    return result;
}

FileManager::Result FileManager::createFolder(const QString& path)
{
    Result result;
    QFileInfo info(path);
    if (info.exists()) {
        result.error = describeIoError(QStringLiteral("Could not create folder."),
                                       QStringLiteral("A file or folder with this name already exists."));
        return result;
    }

    QDir dir;
    if (!dir.mkpath(path)) {
        result.error = describeIoError(QStringLiteral("Could not create folder."),
                                       QStringLiteral("Check the path and your permissions."));
        return result;
    }

    result.ok = true;
    return result;
}

FileManager::Result FileManager::removePath(const QString& path)
{
    Result result;
    QFileInfo info(path);
    if (!info.exists()) {
        result.error = describeIoError(QStringLiteral("Could not delete file."),
                                       QStringLiteral("The path no longer exists."));
        return result;
    }

    if (info.isDir()) {
        QDir dir(path);
        if (!dir.removeRecursively()) {
            result.error = describeIoError(QStringLiteral("Could not delete folder."),
                                           QStringLiteral("The folder may be in use or protected."));
            return result;
        }
    } else if (!QFile::remove(path)) {
        result.error = describeIoError(QStringLiteral("Could not delete file."),
                                       QStringLiteral("The file may be in use or protected."));
        return result;
    }

    result.ok = true;
    return result;
}

FileManager::Result FileManager::renamePath(const QString& from, const QString& to)
{
    Result result;
    if (!QFileInfo::exists(from)) {
        result.error = describeIoError(QStringLiteral("Could not rename file."),
                                       QStringLiteral("The original path no longer exists."));
        return result;
    }
    if (QFileInfo::exists(to)) {
        result.error = describeIoError(QStringLiteral("Could not rename file."),
                                       QStringLiteral("A file or folder with the new name already exists."));
        return result;
    }
    if (!QFile::rename(from, to)) {
        result.error = describeIoError(QStringLiteral("Could not rename file."),
                                       QStringLiteral("Check the new name and your permissions."));
        return result;
    }

    result.ok = true;
    return result;
}

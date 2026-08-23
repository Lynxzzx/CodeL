#pragma once

#include <QString>

class FileManager {
public:
    struct Result {
        bool ok = false;
        QString error;
        QString text;
    };

    static Result readTextFile(const QString& path);
    static Result writeTextFile(const QString& path, const QString& text);
    static Result createFile(const QString& path);
    static Result createFolder(const QString& path);
    static Result removePath(const QString& path);
    static Result renamePath(const QString& from, const QString& to);
    static bool looksBinary(const QByteArray& data);
    static QString describeIoError(const QString& fallback, const QString& details);

private:
    static QString fileErrorString(int errorCode, const QString& path);
};

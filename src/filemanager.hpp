#pragma once
#include <QString>

class FileManager {
public:
    FileManager() = default;
    QString openFile(const QString& path);
    QString saveFile(const QString& path, const QString& content);
};

#include "filemanager.hpp"
#include <QFile>
#include <QTextStream>
#include <QStringConverter>

QString FileManager::openFile(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return "Error opening file";
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    QString content = in.readAll();
    file.close();
    return content;
}

QString FileManager::saveFile(const QString& path, const QString& content) {
    QFile file(path);
    if( !file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return "Error saving file";
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << content;
    file.close();
    return "File saved successfully";
}

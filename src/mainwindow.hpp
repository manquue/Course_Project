#pragma once
#include <QObject>
#include <QMainWindow>
#include <QTextEdit>
#include "filemanager.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();

public slots:
    void openFile();
    void saveFile();
    void saveFileAs();
    void exitApp();

private slots:
    void showError(const QString& message);

private:
    QTextEdit* m_textEdit;
    FileManager* m_fileManager;
    QString m_currentFilePath;
};


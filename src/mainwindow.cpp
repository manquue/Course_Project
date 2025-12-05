#include "mainwindow.hpp"
#include <QToolBar>
#include <QFileDialog>
#include <QStatusBar>

MainWindow::MainWindow() : QMainWindow()
{
    setWindowTitle("Text Editor");

    m_textEdit = new QTextEdit(this);
    setCentralWidget(m_textEdit);

    m_fileManager = new FileManager();

    QToolBar* fileToolBar = addToolBar("File");
    QAction* openAction = new QAction("Open", this);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);
    fileToolBar->addAction(openAction);

    QAction* saveAction = new QAction("Save", this);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);
    fileToolBar->addAction(saveAction);

    QAction* saveAsAction = new QAction("Save As", this);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveFileAs);
    fileToolBar->addAction(saveAsAction);

    QAction* exitAction = new QAction("Exit", this);
    connect(exitAction, &QAction::triggered, this, &MainWindow::exitApp);
    fileToolBar->addAction(exitAction);
}

void MainWindow::openFile() {
    QString path = QFileDialog::getOpenFileName(this, "Open File");
    if(path.isEmpty()) {
        showError("Path is empty");
        return;
    }

    QString content = m_fileManager->openFile(path);
    if (content.isEmpty()) {
        showError("Error file opening");
        return;
    }

    m_textEdit->setPlainText(content);
    m_currentFilePath = path;

    statusBar()->showMessage("File open: " + path);

}

void MainWindow::saveFile() {
    if (m_currentFilePath.isEmpty()) {
        saveFileAs();
        return;
    }

    QString result = m_fileManager->saveFile(m_currentFilePath, m_textEdit->toPlainText());
    if (result.startsWith("Error")) {
        showError(result);
    } else {
        statusBar()->showMessage(result + ": " + m_currentFilePath);
    }
}

void MainWindow::saveFileAs() {
    QString path = QFileDialog::getSaveFileName(this, "Save File As");
    if (path.isEmpty()) {
        showError("Error path is empty");
        return;
    }

    QString result = m_fileManager->saveFile(path, m_textEdit->toPlainText());
    if (result.startsWith("Error")) {
        showError(result);
    } else {
        m_currentFilePath = path;
        statusBar()->showMessage(result + ": " + path);
    }
}

void MainWindow::exitApp() {
    close();
}

void MainWindow::showError(const QString& message) {
    statusBar()->showMessage(message);

}

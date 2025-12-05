#include "tests.hpp"
#include "../src/filemanager.hpp"
#include "../src/mainwindow.hpp"
#include <QTextEdit>
#include <QToolBar>
#include <QAction>

void AllTests::initTestCase() {
}

void AllTests::cleanupTestCase() {
}

void AllTests::init() {
}

void AllTests::cleanup() {
}

void AllTests::testOpenNonexistentFile() {
    qDebug() << "Test: opening a non-existent file";
    FileManager fm;
    auto result = fm.openFile("nonexistent.txt");
    QCOMPARE(result, QString("Error opening file"));
}

void AllTests::testSaveAndOpenFile() {
    qDebug() << "Test: saving and opening a file";
    FileManager fm;
    QString path = "test.txt";
    auto saveResult = fm.saveFile(path, "Hello");
    QCOMPARE(saveResult, QString("File saved successfully"));
    auto openResult = fm.openFile(path);
    QCOMPARE(openResult, QString("Hello"));
}

void AllTests::testSaveError() {
    qDebug() << "Test: file saving error";
    FileManager fm;
    auto saveResult = fm.saveFile("", "Hello");
    QCOMPARE(saveResult, QString("Error saving file"));
}

void AllTests::testWindowTitle() {
    qDebug() << "Test: window title";
    MainWindow w;
    QCOMPARE(w.windowTitle(), QString("Text Editor"));
}

void AllTests::testHasTextEdit() {
    qDebug() << "Test: availability of QTextEdit";
    MainWindow w;
    auto edit = w.findChild<QTextEdit*>();
    QVERIFY2(edit != nullptr, "The MainWindow must contain a QTextEdit");
}

void AllTests::testToolbarActions() {
    qDebug() << "Test: Availability of actions in the toolbar";
    MainWindow w;
    auto toolbar = w.findChild<QToolBar*>();
    QVERIFY2(toolbar != nullptr, "The MainWindow must contain a QToolBar");
    QVERIFY2(!toolbar->actions().isEmpty(), "There should be actions in the toolbar");
}

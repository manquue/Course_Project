#pragma once
#include <QtTest>

class AllTests : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void testOpenNonexistentFile();
    void testSaveAndOpenFile();
    void testSaveError();

    void testWindowTitle();
    void testHasTextEdit();
    void testToolbarActions();
};

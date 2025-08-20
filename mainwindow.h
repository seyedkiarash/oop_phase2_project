// =======================================================================
// =======================================================================
//
//   FILE: src/View/mainwindow.h (Updated)
//
// =======================================================================
// =======================================================================

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPalette>
#include "applicationcontroller.h"
#include "plotter.h"
#include "networkmanager.h"
#include "graphicsview.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    private slots:
        void on_actionNew_triggered();
    void on_actionOpen_triggered();
    void on_actionSave_triggered();
    void on_actionSaveAsSubcircuit_triggered();
    void on_actionAddComponent_triggered();
    void on_actionRunAnalysis_triggered();
    void on_actionStartServer_triggered();
    void on_actionSendData_triggered();
    void on_actionToggleTheme_triggered();
    void onAnalysisCompleted(const QString& resultFilePath);
    void updateStatusBar(const QString& message);
    void onProjectLoaded();
    void onNetworkDataReceived(const QByteArray& data);
    void updateLibrary();
    void onLibraryComponentTriggered();
    void on_actionVoltageProbe_triggered();
    void on_actionCurrentProbe_triggered();
    void on_actionAddMathTrace_triggered();

private:
    void createMenus();
    void createToolBars();
    void applyTheme();

    Ui::MainWindow *ui;
    ApplicationController controller;
    Plotter* plotter;
    NetworkManager networkManager;
    QMenu* libraryMenu;
    GraphicsView* schematicView;

    bool isDarkMode = false;
};
#endif // MAINWINDOW_H
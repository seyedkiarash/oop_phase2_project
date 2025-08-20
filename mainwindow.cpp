// =======================================================================
// =======================================================================
//
//   FILE: src/View/mainwindow.cpp (Updated)
//
// =======================================================================
// =======================================================================

#include "mainwindow.h"
#include "simulationdialog.h"
#include "componentdialog.h"
//#include "mathoperationdialog.h"
#include <QApplication>
#include <QMenuBar>
#include <QToolBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QStatusBar>
#include <QDockWidget>
#include <QTextEdit>
#include <QInputDialog>
#include <QStyleFactory>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QToolButton>
#include <QIcon>
#include <sstream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    createMenus();
    createToolBars();
    plotter = new Plotter(this);

    QToolButton *zoomInButton = new QToolButton();
    zoomInButton->setIcon(QIcon::fromTheme("zoom-in"));
    zoomInButton->setToolTip("بزرگ‌نمایی");
    QToolButton *zoomOutButton = new QToolButton();
    zoomOutButton->setIcon(QIcon::fromTheme("zoom-out"));
    zoomOutButton->setToolTip("کوچک‌نمایی");
    QToolButton *resetZoomButton = new QToolButton();
    resetZoomButton->setIcon(QIcon::fromTheme("zoom-original"));
    resetZoomButton->setToolTip("بازنشانی نما");
    QToolButton *autoZoomButton = new QToolButton();
    autoZoomButton->setIcon(QIcon::fromTheme("zoom-fit-best"));
    autoZoomButton->setToolTip("زوم خودکار (Auto Zoom)");
    QToolButton *addTraceButton = new QToolButton();
    addTraceButton->setIcon(QIcon::fromTheme("list-add"));
    addTraceButton->setToolTip("اضافه کردن سیگنال محاسباتی");

    connect(zoomInButton, &QToolButton::clicked, plotter, &Plotter::zoomIn);
    connect(zoomOutButton, &QToolButton::clicked, plotter, &Plotter::zoomOut);
    connect(resetZoomButton, &QToolButton::clicked, plotter, &Plotter::resetZoom);
    connect(autoZoomButton, &QToolButton::clicked, plotter, &Plotter::autoZoom);
    connect(addTraceButton, &QToolButton::clicked, this, &MainWindow::on_actionAddMathTrace_triggered);

    QHBoxLayout *controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(zoomInButton);
    controlsLayout->addWidget(zoomOutButton);
    controlsLayout->addWidget(resetZoomButton);
    controlsLayout->addWidget(autoZoomButton);
    controlsLayout->addWidget(addTraceButton);
    controlsLayout->addStretch();

    QVBoxLayout *plotterLayout = new QVBoxLayout();
    plotterLayout->addLayout(controlsLayout);
    plotterLayout->addWidget(plotter);
    QWidget *plotterContainer = new QWidget();
    plotterContainer->setLayout(plotterLayout);
    QDockWidget *plotterDock = new QDockWidget("نمایشگر نمودار", this);
    plotterDock->setWidget(plotterContainer);
    addDockWidget(Qt::BottomDockWidgetArea, plotterDock);

    schematicView = new GraphicsView(this);
    schematicView->setModel(controller.getModel());
    setCentralWidget(schematicView);

    connect(&controller, &ApplicationController::analysisCompleted, this, &MainWindow::onAnalysisCompleted);
    connect(&controller, &ApplicationController::statusMessageChanged, this, &MainWindow::updateStatusBar);
    connect(&controller, &ApplicationController::projectLoaded, this, &MainWindow::onProjectLoaded);
    connect(&networkManager, &NetworkManager::logMessage, this, &MainWindow::updateStatusBar);
    connect(&networkManager, &NetworkManager::dataReceived, this, &MainWindow::onNetworkDataReceived);
    connect(&controller, &ApplicationController::libraryChanged, this, &MainWindow::updateLibrary);

    statusBar()->showMessage("آماده.");
    setWindowTitle("Kia-Farzin Circuit Simulator");
    resize(1200, 800);
    applyTheme();
    controller.scanForSubcircuits();
    controller.createNewProject();
}

MainWindow::~MainWindow() {}

 void MainWindow::on_actionAddMathTrace_triggered() {
//     // FIX: Renamed variable from "signals" to "signalNames"
//     QStringList signalNames = plotter->getSignalNames();
//     if (signalNames.count() < 2) {
//         QMessageBox::warning(this, "خطا", "برای انجام عملیات ریاضی حداقل به دو سیگنال نیاز است.");
//         return;
//     }
//
//     MathOperationDialog dialog(signalNames, this);
//     if (dialog.exec() == QDialog::Accepted) {
//         plotter->addMathTrace(dialog.getOperand1(), dialog.getOperand2(), dialog.getOperator(), dialog.getResultName());
//     }
 }

void MainWindow::onProjectLoaded() {
    plotter->clearChart();
    schematicView->updateView();
    updateStatusBar("پروژه بارگذاری شد.");
}

// ... (بقیه کدهای mainwindow.cpp بدون تغییر) ...
void MainWindow::createToolBars() {
    QToolBar *probeToolBar = addToolBar("Probes");
    const QIcon voltageProbeIcon = QIcon::fromTheme("input-mouse");
    QAction *voltageProbeAct = new QAction(voltageProbeIcon, "پراب ولتاژ", this);
    connect(voltageProbeAct, &QAction::triggered, this, &MainWindow::on_actionVoltageProbe_triggered);
    probeToolBar->addAction(voltageProbeAct);
    const QIcon currentProbeIcon = QIcon::fromTheme("input-tablet");
    QAction *currentProbeAct = new QAction(currentProbeIcon, "پراب جریان", this);
    connect(currentProbeAct, &QAction::triggered, this, &MainWindow::on_actionCurrentProbe_triggered);
    probeToolBar->addAction(currentProbeAct);
}
void MainWindow::on_actionVoltageProbe_triggered() {
    centralWidget()->setCursor(Qt::CrossCursor);
    updateStatusBar("پراب ولتاژ فعال شد. برای انتخاب، روی یک گره کلیک کنید.");
}
void MainWindow::on_actionCurrentProbe_triggered() {
    centralWidget()->setCursor(Qt::PointingHandCursor);
    updateStatusBar("پراب جریان فعال شد. برای انتخاب، روی یک المان کلیک کنید.");
}
void MainWindow::createMenus() {
    QMenu *fileMenu = menuBar()->addMenu("فایل");
    fileMenu->addAction("جدید", this, &MainWindow::on_actionNew_triggered);
    fileMenu->addAction("باز کردن...", this, &MainWindow::on_actionOpen_triggered);
    fileMenu->addAction("ذخیره...", this, &MainWindow::on_actionSave_triggered);
    fileMenu->addAction("ذخیره به عنوان تک‌قطبی...", this, &MainWindow::on_actionSaveAsSubcircuit_triggered);
    QMenu *editMenu = menuBar()->addMenu("ویرایش");
    editMenu->addAction("اضافه کردن المان...", this, &MainWindow::on_actionAddComponent_triggered);
    libraryMenu = menuBar()->addMenu("کتابخانه");
    QMenu *simMenu = menuBar()->addMenu("شبیه‌سازی");
    simMenu->addAction("تنظیمات و اجرا...", this, &MainWindow::on_actionRunAnalysis_triggered);
    QMenu* networkMenu = menuBar()->addMenu("شبکه");
    networkMenu->addAction("راه اندازی سرور", this, &MainWindow::on_actionStartServer_triggered);
    networkMenu->addAction("ارسال داده", this, &MainWindow::on_actionSendData_triggered);
    QMenu* settingsMenu = menuBar()->addMenu("تنظیمات");
    settingsMenu->addAction("تغییر تم", this, &MainWindow::on_actionToggleTheme_triggered);
}
void MainWindow::updateLibrary() {
    libraryMenu->clear();
    QStringList subcircuits = controller.getAvailableSubcircuits();
    if (subcircuits.isEmpty()) {
        libraryMenu->addAction("کتابخانه خالی است")->setEnabled(false);
    } else {
        for (const QString &name : subcircuits) {
            QAction *action = libraryMenu->addAction(name);
            connect(action, &QAction::triggered, this, &MainWindow::onLibraryComponentTriggered);
        }
    }
}
void MainWindow::onLibraryComponentTriggered() {
    QAction *action = qobject_cast<QAction*>(sender());
    if (action) {
        QString componentName = action->text();
        controller.addSubcircuitToProject(componentName);
        updateStatusBar("تک‌قطبی " + componentName + " انتخاب شد. روی شماتیک کلیک کنید.");
    }
}
void MainWindow::on_actionSaveAsSubcircuit_triggered() {
    bool ok;
    QString name = QInputDialog::getText(this, "ذخیره به عنوان تک‌قطبی", "نام تک‌قطبی:", QLineEdit::Normal, "", &ok);
    if (ok && !name.isEmpty()) {
        controller.saveAsSubcircuit(name);
    }
}
void MainWindow::on_actionAddComponent_triggered() {
    ComponentDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString componentName = dialog.getSelectedComponent();
        if (!componentName.isEmpty()) {
            updateStatusBar("آماده برای قرار دادن " + componentName + ". روی شماتیک کلیک کنید.");
        }
    }
}
void MainWindow::on_actionRunAnalysis_triggered() {
    SimulationDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        SimulationSettings settings = dialog.getSettings();
        controller.runAnalysis(settings);
    }
}
void MainWindow::on_actionToggleTheme_triggered() {
    isDarkMode = !isDarkMode;
    applyTheme();
}
void MainWindow::applyTheme() {
    if (isDarkMode) {
        QString darkStyleSheet = R"(
            QWidget { background-color: #353535; color: #FFFFFF; border: 0px; }
            QMainWindow, QMenuBar, QMenu { background-color: #2E2E2E; color: #FFFFFF; }
            QMenuBar::item:selected { background-color: #555555; }
            QMenu::item:selected { background-color: #0078D7; color: #FFFFFF; }
            QStatusBar { background-color: #2E2E2E; }
            QDockWidget::title { background-color: #454545; padding: 4px; }
            QTextEdit, QLineEdit, QComboBox, QListWidget { background-color: #252525; border: 1px solid #555555; }
            QListWidget::item:selected { background-color: #0078D7; }
            QPushButton, QToolButton { background-color: #555555; padding: 5px; border-radius: 3px; }
            QPushButton:hover, QToolButton:hover { background-color: #666666; }
            QDialogButtonBox QPushButton { min-width: 80px; }
        )";
        qApp->setStyleSheet(darkStyleSheet);
        plotter->setDarkTheme();
    } else {
        qApp->setStyleSheet("");
        plotter->setLightTheme();
    }
}
void MainWindow::on_actionNew_triggered() { controller.createNewProject(); }
void MainWindow::on_actionOpen_triggered() {
    QString filePath = QFileDialog::getOpenFileName(this, "باز کردن پروژه", "", "فایل پروژه (*.proj)");
    if (!filePath.isEmpty()) controller.loadProject(filePath);
}
void MainWindow::on_actionSave_triggered() {
    QString filePath = QFileDialog::getSaveFileName(this, "ذخیره پروژه", "", "فایل پروژه (*.proj)");
    if (!filePath.isEmpty()) controller.saveProject(filePath);
}
void MainWindow::on_actionStartServer_triggered() {
    bool ok;
    int port = QInputDialog::getInt(this, "راه اندازی سرور", "پورت:", 1234, 1024, 65535, 1, &ok);
    if (ok) networkManager.startServer(port);
}
void MainWindow::on_actionSendData_triggered() {
    if(controller.getModel()->getProjectData().elements.empty()){
        updateStatusBar("خطا: هیچ المانی برای ارسال وجود ندارد.");
        return;
    }
    std::stringstream ss;
    {
        cereal::BinaryOutputArchive archive(ss);
        archive(controller.getModel()->getProjectData().elements.front());
    }
    std::string data_str = ss.str();
    QByteArray data(data_str.c_str(), data_str.length());
    QString ip = QInputDialog::getText(this, "ارسال داده", "آدرس IP سرور:");
    int port = QInputDialog::getInt(this, "ارسال داده", "پورت سرور:");
    if(!ip.isEmpty()) networkManager.sendData(data, ip, port);
}
void MainWindow::onAnalysisCompleted(const QString& resultFilePath) { plotter->loadDataFromFile(resultFilePath); }
void MainWindow::updateStatusBar(const QString& message) { statusBar()->showMessage(message); }

void MainWindow::onNetworkDataReceived(const QByteArray& data) {
    try {
        std::stringstream ss;
        ss.write(data.constData(), data.size());
        cereal::BinaryInputArchive archive(ss);
        std::shared_ptr<Element> receivedElement;
        archive(receivedElement);
        QMessageBox::information(this, "داده شبکه دریافت شد", "یک المان از نوع " + QString::fromStdString(receivedElement->getType()) + " دریافت شد.");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "خطا", "خطا در پردازش داده شبکه: " + QString(e.what()));
    }
}

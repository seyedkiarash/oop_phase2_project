// =======================================================================
// FILE: applicationcontroller.cpp
// =======================================================================
#include "applicationcontroller.h"
#include <fstream>
#include <QDebug>
#include <QDir>
#include <QCoreApplication>

ApplicationController::ApplicationController(QObject *parent) : QObject(parent) {}

CircuitModel* ApplicationController::getModel() { return &model; }

// --- متدهای جدید برای مدیریت تک‌قطبی‌ها ---

void ApplicationController::scanForSubcircuits() {
    availableSubcircuits.clear();
    QDir libraryDir(QCoreApplication::applicationDirPath() + "/library");
    if (!libraryDir.exists()) {
        libraryDir.mkpath("."); // اگر پوشه وجود ندارد، آن را بساز
    }

    QStringList filters;
    filters << "*.sub"; // پسوند فایل‌های تک‌قطبی
    libraryDir.setNameFilters(filters);

    QFileInfoList fileList = libraryDir.entryInfoList();
    for (const QFileInfo &fileInfo : fileList) {
        availableSubcircuits.append(fileInfo.baseName());
    }
    emit libraryChanged(); // به View اطلاع بده که لیست کتابخانه تغییر کرده
}

QStringList ApplicationController::getAvailableSubcircuits() const {
    return availableSubcircuits;
}

void ApplicationController::addSubcircuitToProject(const QString& name) {
    QString filePath = QCoreApplication::applicationDirPath() + "/library/" + name + ".sub";
    std::ifstream is(filePath.toStdString(), std::ios::binary);
    if(is.is_open()){
        cereal::BinaryInputArchive archive(is);
        auto subcircuit = std::make_shared<SubCircuit>();
        archive(*subcircuit);
        subcircuit->name = name.toStdString(); // نام المان را تنظیم کن
        model.getProjectData().elements.push_back(subcircuit);
        emit statusMessageChanged("تک‌قطبی " + name + " به مدار اضافه شد.");
    } else {
        emit statusMessageChanged("خطا در بارگذاری تک‌قطبی: " + name);
    }
}

void ApplicationController::saveAsSubcircuit(const QString& name) {
    if (name.isEmpty()) return;

    SubCircuit subcircuit;
    subcircuit.internalElements = model.getProjectData().elements;
    // TODO: تعریف گره‌های ورودی/خروجی

    QString filePath = QCoreApplication::applicationDirPath() + "/library/" + name + ".sub";
    std::ofstream os(filePath.toStdString(), std::ios::binary);
    if(os.is_open()){
        cereal::BinaryOutputArchive archive(os);
        archive(subcircuit);
        emit statusMessageChanged("مدار فعلی با نام " + name + " در کتابخانه ذخیره شد.");
        scanForSubcircuits(); // کتابخانه را دوباره اسکن کن
    } else {
        emit statusMessageChanged("خطا در ذخیره تک‌قطبی.");
    }
}

// --- پایان متدهای جدید ---


void ApplicationController::createNewProject() {
    model.getProjectData().clear();
    emit projectLoaded();
    emit statusMessageChanged("پروژه جدید ایجاد شد.");
}
void ApplicationController::runAnalysis(const SimulationSettings& settings) {
    emit statusMessageChanged("تحلیل در حال اجرا است...");
    std::string outputFilePath = "analysis_result.txt";
    bool success = model.runAnalysis(settings, outputFilePath);
    if (success) {
        emit statusMessageChanged("تحلیل با موفقیت انجام شد.");
        emit analysisCompleted(QString::fromStdString(outputFilePath));
    } else {
        emit statusMessageChanged("خطا در اجرای تحلیل.");
    }
}
void ApplicationController::saveProject(const QString& filePath) {
    if (filePath.isEmpty()) return;
    emit statusMessageChanged("در حال ذخیره پروژه...");
    std::ofstream os(filePath.toStdString(), std::ios::binary);
    if(os.is_open()){
        cereal::BinaryOutputArchive archive(os);
        archive(model.getProjectData());
        emit statusMessageChanged("پروژه با موفقیت در " + filePath + " ذخیره شد.");
    } else {
        emit statusMessageChanged("خطا: امکان باز کردن فایل برای ذخیره وجود ندارد.");
    }
}
void ApplicationController::loadProject(const QString& filePath) {
    if (filePath.isEmpty()) return;
    emit statusMessageChanged("در حال بارگذاری پروژه...");
    std::ifstream is(filePath.toStdString(), std::ios::binary);
    if(is.is_open()){
        cereal::BinaryInputArchive archive(is);
        archive(model.getProjectData());
        emit projectLoaded();
        emit statusMessageChanged("پروژه با موفقیت از " + filePath + " بارگذاری شد.");
    } else {
        emit statusMessageChanged("خطا: فایل پروژه یافت نشد.");
    }
}

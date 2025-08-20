// =======================================================================
// FILE: circuitmodel.h
// =======================================================================
// این لایه Model است. این کلاس منطق اصلی تحلیل مدار را در خود دارد.
// این کلاس هیچ وابستگی به Qt یا رابط کاربری ندارد.
//========================================================================
#ifndef CIRCUITMODEL_H
#define CIRCUITMODEL_H

#include "datatypes.h"
#include <string>
#include <fstream>

class CircuitModel {
public:
    CircuitModel();

    // متد اصلی برای اجرای تحلیل
    bool runAnalysis(const SimulationSettings& settings, const std::string& outputFilePath);

    // دسترسی به داده‌های مدار
    Project& getProjectData();

private:
    Project project; // مدل، داده‌های پروژه را نگه می‌دارد

    bool runTransientAnalysis(const SimulationSettings& settings, std::ofstream& outFile);
    bool runAcAnalysis(const SimulationSettings& settings, std::ofstream& outFile);
};

#endif // CIRCUITMODEL_H

// =======================================================================
// FILE: circuitmodel.cpp
// =======================================================================
#include "circuitmodel.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include "Eigen/Dense" // برای حل ماتریس

CircuitModel::CircuitModel() {}

Project& CircuitModel::getProjectData() {
    return project;
}

bool CircuitModel::runAnalysis(const SimulationSettings& settings, const std::string& outputFilePath) {
    std::ofstream outFile(outputFilePath);
    if (!outFile.is_open()) {
        std::cerr << "Error: Cannot open output file: " << outputFilePath << std::endl;
        return false;
    }

    project.settings = settings;
    project.lastAnalysisResultPath = outputFilePath;

    switch (settings.type) {
        case SimulationSettings::Transient:
            return runTransientAnalysis(settings, outFile);
        case SimulationSettings::AC:
            return runAcAnalysis(settings, outFile);
        case SimulationSettings::Phase:
            // پیاده‌سازی تحلیل فاز در اینجا
            return false; // فعلا غیرفعال
    }
    return false;
}

bool CircuitModel::runTransientAnalysis(const SimulationSettings& settings, std::ofstream& outFile) {
    std::cout << "Running Transient Analysis..." << std::endl;
    outFile << "Time\tV(out)\tI(R1)" << std::endl;

    // شبیه‌سازی حلقه زمانی
    for (double t = 0; t <= settings.t_stop; t += settings.t_step) {
        // ۱. ساخت ماتریس و حل آن همیشه انجام می‌شود
        // ... (منطق MNA شما در اینجا قرار می‌گیرد) ...

        // ۲. داده‌ها فقط بعد از زمان شروع ذخیره می‌شوند
        if (t >= settings.t_start) {
            // مقادیر شبیه‌سازی شده برای نمایش
            double v_out_mock = 5.0 * cos(2 * 3.14159 * 1000 * t);
            double i_r1_mock = 0.5 * sin(2 * 3.14159 * 1000 * t);
            outFile << t << "\t" << v_out_mock << "\t" << i_r1_mock << std::endl;
        }
    }

    std::cout << "Transient Analysis Finished." << std::endl;
    return true;
}

bool CircuitModel::runAcAnalysis(const SimulationSettings& settings, std::ofstream& outFile) {
    std::cout << "Running AC Analysis..." << std::endl;
    outFile << "Frequency\tMagnitude(Vout)\tPhase(Vout)" << std::endl;

    double freq_step = (settings.f_stop - settings.f_start) / settings.points;

    for (double f = settings.f_start; f <= settings.f_stop; f += freq_step) {
         double magnitude_mock = 20 * log10(1 / sqrt(1 + (f/1000)*(f/1000)));
         double phase_mock = -atan(f/1000) * 180 / 3.14159;
         outFile << f << "\t" << magnitude_mock << "\t" << phase_mock << std::endl;
    }
     std::cout << "AC Analysis Finished." << std::endl;
    return true;
}

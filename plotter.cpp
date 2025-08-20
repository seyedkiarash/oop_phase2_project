// =======================================================================
// FILE: plotter.cpp
// =======================================================================
#include "plotter.h"
#include <QThread>
#include <QFile>
#include <QTextStream>
#include <QValueAxis>
#include <QColorDialog>
#include <QMessageBox>
#include <QDebug>
#include <limits>

// --- DataReader Implementation ---
DataReader::DataReader(const QString& path) : filePath(path) {}
void DataReader::process() {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit error("Cannot open data file: " + filePath);
        emit finished();
        return;
    }
    QTextStream in(&file);
    if(!in.atEnd()) {
        QString headerLine = in.readLine();
        QStringList headers = headerLine.split('\t', Qt::SkipEmptyParts);
        emit headersReady(headers);
    }
    QList<QList<QPointF>> dataChunks;
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split('\t', Qt::SkipEmptyParts);
        if (parts.size() < 2) continue;
        double x_val = parts[0].toDouble();
        for(int i = 1; i < parts.size(); ++i) {
            if(dataChunks.size() <= (i-1)) dataChunks.append(QList<QPointF>());
            dataChunks[i-1].append(QPointF(x_val, parts[i].toDouble()));
        }
        if(!dataChunks.isEmpty() && dataChunks.first().size() >= 1000) {
            for(int i = 0; i < dataChunks.size(); ++i) emit dataChunkReady(dataChunks[i], i);
            dataChunks.clear();
        }
    }
    if(!dataChunks.isEmpty() && !dataChunks.first().isEmpty()){
        for(int i = 0; i < dataChunks.size(); ++i) emit dataChunkReady(dataChunks[i], i);
    }
    emit finished();
}

// --- Plotter Implementation ---
Plotter::Plotter(QWidget *parent) : QChartView(new QChart(), parent) {
    chart = QChartView::chart();
    chart->setAnimationOptions(QChart::SeriesAnimations);
    setRenderHint(QPainter::Antialiasing);
    setRubberBand(QChartView::RectangleRubberBand);
}

void Plotter::handleLegendMarkerClicked() {
    QLegendMarker* marker = qobject_cast<QLegendMarker*>(sender());
    if (marker) {
        auto series = qobject_cast<QLineSeries*>(marker->series());
        if (!series) return;
        auto originalAnimationOptions = chart->animationOptions();
        chart->setAnimationOptions(QChart::NoAnimation);
        QColor color = QColorDialog::getColor(series->pen().color(), this, "انتخاب رنگ سیگنال");
        if (color.isValid()) {
            QPen pen = series->pen();
            pen.setColor(color);
            series->setPen(pen);
            if (!series->attachedAxes().isEmpty()) {
                QAbstractAxis* seriesAxis = series->attachedAxes().value(1);
                if (seriesAxis) seriesAxis->setLinePenColor(color);
            }
        }
        chart->setAnimationOptions(originalAnimationOptions);
    }
}

void Plotter::zoomIn() { chart->zoom(1.2); }
void Plotter::zoomOut() { chart->zoom(1.0 / 1.2); }
void Plotter::resetZoom() { chart->zoomReset(); }

void Plotter::autoZoom() {
    if (chart->series().isEmpty()) return;

    double minX = std::numeric_limits<double>::max();
    double maxX = std::numeric_limits<double>::lowest();
    double minY_L = std::numeric_limits<double>::max();
    double maxY_L = std::numeric_limits<double>::lowest();
    double minY_R = std::numeric_limits<double>::max();
    double maxY_R = std::numeric_limits<double>::lowest();

    bool leftAxisUsed = false;
    bool rightAxisUsed = false;

    for (QAbstractSeries *abstractSeries : chart->series()) {
        auto series = qobject_cast<QLineSeries*>(abstractSeries);
        if (!series || series->points().isEmpty()) continue;

        for (const QPointF &p : series->points()) {
            minX = qMin(minX, p.x());
            maxX = qMax(maxX, p.x());

            if (series->attachedAxes().contains(axisY_Left)) {
                minY_L = qMin(minY_L, p.y());
                maxY_L = qMax(maxY_L, p.y());
                leftAxisUsed = true;
            }
            if (series->attachedAxes().contains(axisY_Right)) {
                minY_R = qMin(minY_R, p.y());
                maxY_R = qMax(maxY_R, p.y());
                rightAxisUsed = true;
            }
        }
    }

    if (axisX) axisX->setRange(minX, maxX);
    if (leftAxisUsed && axisY_Left) {
        double margin = (maxY_L - minY_L) * 0.05; // 5% margin
        axisY_Left->setRange(minY_L - margin, maxY_L + margin);
    }
    if (rightAxisUsed && axisY_Right) {
        double margin = (maxY_R - minY_R) * 0.05;
        axisY_Right->setRange(minY_R - margin, maxY_R + margin);
    }
}

bool Plotter::isDarkMode() const { return chart->theme() == QChart::ChartThemeDark; }
void Plotter::setLightTheme() {
    chart->setTheme(QChart::ChartThemeLight);
    chart->legend()->setLabelColor(Qt::black);
    if(axisX) { axisX->setTitleBrush(Qt::black); axisX->setLabelsBrush(Qt::black); }
    if(axisY_Left) { axisY_Left->setTitleBrush(Qt::black); axisY_Left->setLabelsBrush(Qt::black); }
    if(axisY_Right) { axisY_Right->setTitleBrush(Qt::black); axisY_Right->setLabelsBrush(Qt::black); }
}
void Plotter::setDarkTheme() {
    chart->setTheme(QChart::ChartThemeDark);
    chart->legend()->setLabelColor(Qt::white);
    if(axisX) { axisX->setTitleBrush(Qt::white); axisX->setLabelsBrush(Qt::white); }
    if(axisY_Left) { axisY_Left->setTitleBrush(Qt::white); axisY_Left->setLabelsBrush(Qt::white); }
    if(axisY_Right) { axisY_Right->setTitleBrush(Qt::white); axisY_Right->setLabelsBrush(Qt::white); }
}
void Plotter::loadDataFromFile(const QString& filePath) {
    clearChart();
    QThread* thread = new QThread;
    DataReader* reader = new DataReader(filePath);
    reader->moveToThread(thread);
    connect(thread, &QThread::started, reader, &DataReader::process);
    connect(reader, &DataReader::finished, thread, &QThread::quit);
    connect(reader, &DataReader::finished, reader, &DataReader::deleteLater);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    connect(reader, &DataReader::dataChunkReady, this, &Plotter::addDataChunk);
    connect(reader, &DataReader::headersReady, this, &Plotter::setupAxesAndLegend);
    thread->start();
}
void Plotter::setupAxesAndLegend(const QStringList& headers) {
    if (headers.size() < 2) return;
    axisX = new QValueAxis;
    axisX->setTitleText(headers[0]);
    chart->addAxis(axisX, Qt::AlignBottom);
    for (int i = 1; i < headers.size(); ++i) {
        auto series = new QLineSeries();
        series->setName(headers[i]);
        chart->addSeries(series);
        series->attachAxis(axisX);
        if (headers[i].toLower().contains('v')) {
            if (!axisY_Left) {
                axisY_Left = new QValueAxis;
                axisY_Left->setTitleText("Voltage (V)");
                chart->addAxis(axisY_Left, Qt::AlignLeft);
            }
            series->attachAxis(axisY_Left);
        } else if (headers[i].toLower().contains('i')) {
            if (!axisY_Right) {
                axisY_Right = new QValueAxis;
                axisY_Right->setTitleText("Current (A)");
                chart->addAxis(axisY_Right, Qt::AlignRight);
            }
            series->attachAxis(axisY_Right);
        }
    }
    for (QLegendMarker* marker : chart->legend()->markers()) {
        connect(marker, &QLegendMarker::clicked, this, &Plotter::handleLegendMarkerClicked);
    }
    isDarkMode() ? setDarkTheme() : setLightTheme();
}
void Plotter::addDataChunk(const QList<QPointF>& data, int seriesIndex) {
    if (chart->series().size() <= seriesIndex) {
        qWarning() << "Series index out of bounds";
        return;
    }
    auto series = static_cast<QLineSeries*>(chart->series().at(seriesIndex));
    series->append(data);
    if (series->points().size() == data.size()) {
        autoZoom(); // پس از بارگذاری اولین تکه داده، زوم خودکار انجام شود
    }
}
void Plotter::clearChart() {
    chart->removeAllSeries();
    if(axisX) { chart->removeAxis(axisX); delete axisX; axisX = nullptr; }
    if(axisY_Left) { chart->removeAxis(axisY_Left); delete axisY_Left; axisY_Left = nullptr; }
    if(axisY_Right) { chart->removeAxis(axisY_Right); delete axisY_Right; axisY_Right = nullptr; }
}

// =======================================================================
// FILE: plotter.h
// =======================================================================
#ifndef PLOTTER_H
#define PLOTTER_H

#include <QtCharts>
#include <QChartView>
#include <QObject>

class DataReader : public QObject {
    Q_OBJECT
public:
    explicit DataReader(const QString& path);

    public slots:
        void process();

    signals:
        void dataChunkReady(const QList<QPointF>& data, int seriesIndex);
    void headersReady(const QStringList& headers);
    void finished();
    void error(const QString& err);

private:
    QString filePath;
};


class Plotter : public QChartView {
    Q_OBJECT
public:
    explicit Plotter(QWidget *parent = nullptr);

    public slots:
        void loadDataFromFile(const QString& filePath);
    void addDataChunk(const QList<QPointF>& data, int seriesIndex);
    void setupAxesAndLegend(const QStringList& headers);
    void clearChart();
    void setDarkTheme();
    void setLightTheme();
    void zoomIn();
    void zoomOut();
    void resetZoom();
    void autoZoom(); // <-- اسلات جدید برای زوم خودکار

    private slots:
        void handleLegendMarkerClicked();

private:
    bool isDarkMode() const;
    QChart *chart;
    QValueAxis *axisX = nullptr;
    QValueAxis *axisY_Left = nullptr;
    QValueAxis *axisY_Right = nullptr;
};

#endif // PLOTTER_H

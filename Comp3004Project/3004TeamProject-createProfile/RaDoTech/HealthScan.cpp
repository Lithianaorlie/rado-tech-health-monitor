#include "HealthScan.h"
#include <QDebug>

HealthScan::HealthScan(QObject *parent) : QObject(parent) {}

void HealthScan::initializeScan() {
    metrics.clear();
    qDebug() << "Health scan initialized.";
}

void HealthScan::startMetering(const QString &profileName) {
    qDebug() << "Starting health scan for profile:" << profileName;
}

void HealthScan::collectDataPoint(int pointIndex) {
    if (pointIndex < 24) {
        double data = 50.0 + (rand() % 50); // Simulate data collection
        metrics.append(data);
        emit scanPointCompleted(pointIndex);
        qDebug() << "Data collected for point" << pointIndex << ":" << data;
    }
}

void HealthScan::finalizeScan() {
    emit scanCompleted();
    qDebug() << "Health scan completed.";
}

QVector<double> HealthScan::getCollectedMetrics() const {
    return metrics;
}

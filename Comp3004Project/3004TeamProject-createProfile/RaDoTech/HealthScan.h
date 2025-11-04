#ifndef HEALTHSCAN_H
#define HEALTHSCAN_H

#include <QObject>
#include <QString>
#include <QVector>

class HealthScan : public QObject {
    Q_OBJECT

public:
    explicit HealthScan(QObject *parent = nullptr);

    void initializeScan();
    void startMetering(const QString &profileName);
    void collectDataPoint(int pointIndex);
    void finalizeScan();
    QVector<double> getCollectedMetrics() const;

signals:
    void scanPointCompleted(int pointIndex);
    void scanCompleted();

private:
    QVector<double> metrics; // Stores collected data for 24 points
};

#endif // HEALTHSCAN_H


#ifndef SCAN_H
#define SCAN_H

#include <QString>
#include <QList>

class Scan {
public:
    Scan(double bodyTemp, double bpLeftHand, double bpRightHand, double heartRate,
         double sleepingTime, double currWeight, const QString &emotionalState,
         int overallFeeling, const QString &notes);
    Scan();
    double bodyTemp;
    double bpLeftHand;
    double bpRightHand;
    double heartRate;
    double sleepingTime;
    double currWeight;
    QString emotionalState;
    int overallFeeling;
    QString notes;
    QString getRecommendations() const;


    bool completeScan();
    void restartFullScan();
    void redoScan();
    void generateMetrics();
    void showResults();
    void generateRecommendations();
    void initializeScan();
    void startMetering(const QString &profileName);
    void collectDataPoint(int pointIndex);
    void finalizeScan();
    QVector<double> getCollectedMetrics() const;

private:
    QVector<double> metrics; // Stores collected data for 24 points
};
#endif // SCAN_H

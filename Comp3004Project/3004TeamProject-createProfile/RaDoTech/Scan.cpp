#include <ctime>
#include <QDateTime>
#include "Scan.h"
#include <iostream>

Scan::Scan(double bodyTemp, double bpLeftHand, double bpRightHand, double heartRate,
           double sleepingTime, double currWeight, const QString &emotionalState,
           int overallFeeling, const QString &notes)
    : bodyTemp(bodyTemp), bpLeftHand(bpLeftHand), bpRightHand(bpRightHand),
      heartRate(heartRate), sleepingTime(sleepingTime), currWeight(currWeight),
      emotionalState(emotionalState), overallFeeling(overallFeeling), notes(notes) {
    metrics.clear();
}
Scan::Scan()
    : bodyTemp(0.0), bpLeftHand(0.0), bpRightHand(0.0), heartRate(0.0),
    sleepingTime(0.0), currWeight(0.0), emotionalState("Unknown"),
    overallFeeling(0), notes("No notes") {}

void Scan::initializeScan() {
    metrics.clear();
    std::cout << "Health scan initialized." << std::endl;
}

void Scan::startMetering(const QString &profileName) {
    std::cout << "Starting health scan for profile:" + profileName.toStdString() << std::endl;
}

void Scan::collectDataPoint(int pointIndex) {
    if (pointIndex < 24) {
        double data = 50.0 + (rand() % 50);
        metrics.append(data);
        std::cout << "Data collected for point" << pointIndex << ":" << data << std::endl;
    }
}

void Scan::finalizeScan() {

    std::cout << "Health scan completed." << std::endl;
}

QVector<double> Scan::getCollectedMetrics() const {
    return metrics;
}
bool Scan::completeScan() {

    static bool seeded = false;
    if (!seeded) {
        std::srand(std::time(nullptr));
        seeded = true;
    }


    //Body temperature between 36.5°C and 39.5°C
    bodyTemp = 36.5 + (std::rand() % 30) / 10.0;
    //Blood pressure between ~100 to 129 (just a random rough range)
    bpLeftHand = 100 + std::rand() % 30;
    bpRightHand = 100 + std::rand() % 30;
    //Heart rate between 60 and 100 bpm
    heartRate = 60 + std::rand() % 41;
    //Sleeping time between 4 and 8 hours
    sleepingTime = 4 + std::rand() % 5;
    //Weight between 70 and 75 kg
    currWeight = 70 + std::rand() % 6;

    QStringList emotionalStates = {"Happy", "Sad", "Neutral", "Stressed", "Energetic"};
    emotionalState = emotionalStates.at(std::rand() % emotionalStates.size());

    //overallFeeling: 1 - 3
    overallFeeling = 1 + std::rand() % 3;

    //Date and time of scan
    QDateTime currentTime = QDateTime::currentDateTime();
    QString dateTimeString = currentTime.toString("yyyy-MM-dd HH:mm:ss");
    notes = dateTimeString;


    std::cout << "Scan completed with random data." << std::endl;
    return true;
}

void Scan::restartFullScan() {
    std::cout << "Full scan restarted." << std::endl;
}

void Scan::redoScan() {
    std::cout << "Scan redone." << std::endl;
}

void Scan::generateMetrics() {
    std::cout << "Metrics generated." << std::endl;
}

void Scan::showResults() {
    std::cout << "Results shown." << std::endl;
}

void Scan::generateRecommendations() {
    std::cout << "Recommendations generated." << std::endl;
}
QString Scan::getRecommendations() const {
    QString rec = "Recommendations based on your health data:\n";

    if (heartRate > 100) {
        rec += "- Consider moderate exercise and stress-reducing activities.\n";
    } else {
        rec += "- Your heart rate is within a normal range. Keep maintaining a healthy lifestyle.\n";
    }

    if (bpLeftHand > 130 || bpRightHand > 130) {
        rec += "- Monitor your blood pressure and consider seeing a specialist.\n"
               "  Reduce sodium intake and engage in regular physical activities.\n";
    } else {
        rec += "- Blood pressure is stable. Keep up the good work!\n";
    }

    if (emotionalState.toLower().contains("happy")) {
        rec += "- Maintain positive activities that keep you emotionally healthy.\n";
    } else {
        rec += "- Consider mindfulness activities or talking to a friend or professional.\n";
    }

    if (sleepingTime < 7) {
        rec += "- Increase your sleep time to at least 7-8 hours for better health.\n";
    }

    return rec;
}

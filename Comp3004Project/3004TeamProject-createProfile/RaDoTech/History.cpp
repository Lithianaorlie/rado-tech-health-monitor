#include "History.h"
#include <iostream>
using namespace std;

Scan* History::selectScan(int id) {
    if(id >= 0 && id < scans.size()) {
        return scans[id];
    }
    return nullptr;
}



void History::openScan(Scan* scan) {
    std::cout << "Scan opened." << std::endl;
}

void History::showAnalysis() {
    if (scans.isEmpty()) {
        cout << "No scan is available." << endl;
        return;
    }

    cout << "Showing analysis:" << endl;
    for (int i = 0; i < scans.size(); ++i) {
        Scan* scan = scans.at(i);
        cout << "Scan " << i << " (" << scan->notes.toStdString() << "):" << endl;
        cout << "Body Temperature: " << scan->bodyTemp << "°C" << endl;
        cout << "Heart Rate: " << scan->heartRate << " bpm" << endl;
        cout << "Blood Pressure (Left Hand): " << scan->bpLeftHand << " mmHg" << endl;
        cout << "Blood Pressure (Right Hand): " << scan->bpRightHand << " mmHg" << endl;
        cout << "Sleeping Time: " << scan->sleepingTime << " hours" << endl;
        cout << "Weight: " << scan->currWeight << " kg" << endl;
        cout << "Emotional State: " << scan->emotionalState.toStdString() << endl;
        cout << "Overall Feeling: " << scan->overallFeeling << endl;
        cout << "Notes: " << scan->notes.toStdString() << endl;
        cout << "------------------------------------" << endl;
    }
}

void History::showRecommendations() {
    if (scans.isEmpty()) {
        cout << "No scan is available." << endl;
        return;
    }

    cout << "Showing recommendations:" << endl;
    for (int i = 0; i < scans.size(); ++i) {
        Scan* scan = scans.at(i);
        QString recommendations = scan->getRecommendations();
        cout << "Recommendations for scan " << i << ":" << endl;
        cout << recommendations.toStdString() << endl;
    }
}

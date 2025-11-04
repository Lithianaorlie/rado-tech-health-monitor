
#ifndef HISTORY_H
#define HISTORY_H

#include "Scan.h"
#include <QString>
#include <QList>

class History {
public:
    History() {}
    Scan* selectScan(int id);
    void addScan(Scan* scan) { scans.push_back(scan); }
    void openScan(Scan* scan);
    void showAnalysis();
    void showRecommendations();
    int getScanCount() const { return scans.size(); }

private:
    QVector<Scan*> scans;




};



#endif // HISTORY_H

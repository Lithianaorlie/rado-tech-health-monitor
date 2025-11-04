#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QListWidgetItem>
#include <QtCharts/QChartView>
#include <QQueue>
#include <QTimer>

#include "Scan.h"
#include "defs.h"
#include "Appsystem.h"
#include "History.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void displayQueuedMessage(const QString &message);
    void processNextMessage();

public slots:
    void updateProfile();
    void updateBatteryLabel(const QString &info);       
    void updateAllBatteryLabels(const QString &info);   
    void handleLowBatteryWarning();                    
    void onMessageTimerTimeout();                  
    void onDisableAllUI();                         

private slots:
    void changeScreen(int screenIndex);
    void loadHistory();
    void showDiagramForSelectedScan();
    void showDetailedExplanation();
    void showRecommendations();
    void downloadApp();
    void uninstallApp();
    void login();
    void logout();
    void navigateToCreateProfile();
    void saveProfile();
    void deleteProfile(const QString &user);
    void updateProfileView();
    void test();
    void on_measureNowButton_clicked();
    void on_startScanButton_clicked();
    void on_nextPointButton_clicked();
    void on_finalizeScanButton_clicked();

private:
    Ui::MainWindow *ui;
    AppSystem *appSys;
    Scan *currentScan;
    QQueue<QString> messageQueue;
    QTimer *messageTimer;
    QChartView *chartView;
    bool editMode;
    bool isMessageDisplayed;

    void populateDiagramScreen(Scan *scan);
    void populateIndicatorsScreen(Scan *scan);
};

#endif // MAINWINDOW_H

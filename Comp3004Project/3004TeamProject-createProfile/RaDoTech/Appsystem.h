#ifndef APPSYSTEM_H
#define APPSYSTEM_H
#include <QObject>
#include <QCoreApplication>
#include "Profile.h"

#include "History.h"
#include <QDebug>
#include <QLabel>
#include <QTimer>
#include <QString>
#include <QRegularExpression>

class AppSystem : public QObject{
    Q_OBJECT

    public:
        History* history;

        AppSystem();
        ~AppSystem();
        void download();
        int getProfileCount(){return profileCount;}
        void setCurrProfile(const QString& user){currProfile = user;}
        const QString getcurrUser(){return currProfile;}
        Profile* getProfile(const QString& user);
        Profile* getProfileByIndex(int id);
        int getProfileIndex(const QString& user);
        bool createProfile(const QString& fname, const QString& lname, const QString& gender, double weight, double height, int birthYear, int birthMonth, int birthDay, const QString& country, int phone, const QString& email, const QString& password);
        bool updateProfile(const QString& fname, const QString& lname, const QString& gender, double weight, double height, int birthYear, int birthMonth, int birthDay, const QString& country, int phone, const QString& email, const QString& password);
        void removeProfile(const QString& user);
        bool loginSuccessful(const QString& user, const QString& pass);
        bool passwordGood(const QString& password, const QString& confirmPass);
        void printCurrUser(){qDebug() << "currUser: " << currProfile;}
        void simulateBatteryUsage();
        QString getBatteryInfo() const;
        void shutdownSystem();
        void saveState();
        void pauseTreatment();
        void startBatterySimulation();
        void onInstallButtonClicked();
        History* getHistory() { return history; }

    private:
        Profile** profiles;
        int profileCount;
        QString currProfile;
        int batteryPercentage;
        QString batteryStatus;
        QTimer* batteryTimer;
        bool isAppDownloaded = false;

    signals:
        void profileChanged();
        void profileCountChanged();
        void updateBatteryLabel(const QString &info);
        void lowBatteryWarning(const QString& warning);
        void treatmentStopped(const QString& warning);
        void treatmentPaused(const QString& warning);
        void systemShutdown(const QString& warning);
        void disableAllUI();
        void disableTreatmentUI();
        void showMessageToUser(const QString& warning);
};

#endif // APPSYSTEM_H

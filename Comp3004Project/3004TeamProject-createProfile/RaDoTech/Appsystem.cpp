#include "Appsystem.h"
#include <QDebug>

//constructor
AppSystem::AppSystem()
    : batteryPercentage(100),
      batteryStatus("Normal"),
      batteryTimer(new QTimer(this)),
      profileCount(0),
      profiles(new Profile*[5]),
      currProfile(""),
      history(new History())
{
    connect(batteryTimer, &QTimer::timeout, this, &AppSystem::simulateBatteryUsage);
    batteryTimer->start(60000);
}


//deconstructor
AppSystem::~AppSystem() {
    delete history;
    for(int i = 0; i<profileCount; i++){
        delete profiles[i];
    }
    delete profiles;
    delete batteryTimer;
    delete[] profiles;
}

//download RadoTech app
void AppSystem::download(){
    qInfo("RadoTech app downloaded");
    isAppDownloaded = true;
    startBatterySimulation();
}

//returns the profile with the username 'user'
//returns nullptr if no matching profile
Profile* AppSystem::getProfile(const QString& user){
    for(int i = 0; i<profileCount; i++){
        if(user.compare(profiles[i]->getUsername(), Qt::CaseSensitive) == 0){
            return profiles[i];
        }
    }
    return nullptr;
}

//returns the profile at index 'id'
Profile* AppSystem::getProfileByIndex(int id){
    return profiles[id];
}

//returns the index of the profile with username 'user'
//returns -1 if no matching profile exists
int AppSystem::getProfileIndex(const QString& user){
    for(int i = 0; i<profileCount; i++){
        if(user.compare(profiles[i]->getUsername(), Qt::CaseSensitive) == 0){
            return i;
        }
    }
    return -1;
}

//create a new user profile
//returns true if successful
//returns false if user profile is not created successfully
bool AppSystem::createProfile(const QString& fname, const QString& lname, const QString& gender, double weight, double height, int birthYear, int birthMonth, int birthDay, const QString& country, int phone, const QString& email, const QString& password){
    //create a new profile with the given parameters
    Profile* newProfile = new Profile(fname, lname, gender, weight, height, birthYear, birthMonth, birthDay, country, phone, email, password);
    //add the new profile at the first empty profile slot
    profiles[profileCount] = newProfile;
    newProfile->printProfile();
    profileCount++;
    //set the current profile to the newly created profile
    currProfile = newProfile->getUsername();
    //emit signals to MainWindow to change ui
    emit profileChanged();
    emit profileCountChanged();
    return true;
}

//update's the current profile with the given parameters
//returns true if successful
//returns false otherwise
bool AppSystem::updateProfile(const QString& fname, const QString& lname, const QString& gender, double weight, double height, int birthYear, int birthMonth, int birthDay, const QString& country, int phone, const QString& email, const QString& password){
    //set the properties of the profile with the parameters given
    int pfIndex = getProfileIndex(currProfile);
    profiles[pfIndex]->setFirstName(fname);
    profiles[pfIndex]->setLastName(lname);
    profiles[pfIndex]->setGender(gender);
    profiles[pfIndex]->setWeight(weight);
    profiles[pfIndex]->setHeight(height);
    profiles[pfIndex]->setBirthYear(birthYear);
    profiles[pfIndex]->setBirthMonth(birthMonth);
    profiles[pfIndex]->setBirthDay(birthDay);
    profiles[pfIndex]->setCountry(country);
    profiles[pfIndex]->setPhone(phone);
    profiles[pfIndex]->setEmail(email);
    profiles[pfIndex]->setPassword(password);
    //emit signal to MainWindow to change the ui
    emit profileChanged();
    return true;
}

//removes the profile with the username 'user' from the list of profiles and deletes it
void AppSystem::removeProfile(const QString& user){
    //get the index of the profile that will be removed
    int removeAtIndex = getProfileIndex(user);
    //return if no matching profile exists
    if(removeAtIndex == -1){return;}
    //delete the profile
    else{
        delete profiles[removeAtIndex];
    }
    //shift the other profiles
    for(int j = removeAtIndex; j<profileCount-1; j++){
        profiles[j] = profiles[j+1];
    }
    profileCount--;
    profiles[profileCount] = nullptr;
    emit profileCountChanged();
}

//verifies that a profile with username 'user' exists and that the password 'pass' is correct
//return true if login is successful
//return false otherwise
bool AppSystem::loginSuccessful(const QString &user, const QString &pass){
    Profile* profile = getProfile(user);
    //return false if profile does not exist
    if(profile == nullptr){
        return false;
    }
    const QString password = profile->getPassword();
    //return false if password is incorrect
    if(pass.compare(password, Qt::CaseSensitive) != 0){
        return false;
    }
    return true;
}

//verify that the password matches with the password confirmation when the user is creating or updating a profile
bool AppSystem::passwordGood(const QString& password, const QString& confirmPass){
    if(password.compare(confirmPass, Qt::CaseSensitive) != 0){
        return false;
    }
    return true;
}

//Part dealing with Battery percentage display and warnings
void AppSystem::startBatterySimulation() {
    if (!batteryTimer) {
        batteryTimer = new QTimer(this);
        connect(batteryTimer, &QTimer::timeout, this, &AppSystem::simulateBatteryUsage);
    }

    if (isAppDownloaded) {
        batteryTimer->start(10000);
        emit updateBatteryLabel(getBatteryInfo());
    }
}
void AppSystem::onInstallButtonClicked() {
    isAppDownloaded = true;
    emit showMessageToUser("App installed successfully. Starting battery simulation...");
    startBatterySimulation();
}


void AppSystem::simulateBatteryUsage() {
    // Only start battery logic if the app is downloaded
    if (!isAppDownloaded) return;

    //qDebug() << "Current percentage:" << batteryPercentage << "%";

    // Decrease battery percentage after processing the current value
        if (batteryPercentage > 0) {
            batteryPercentage -= 1;
            emit updateBatteryLabel(getBatteryInfo());
        }

    if (batteryPercentage == 0) {
        batteryStatus = "Empty";
        emit treatmentStopped("Battery empty. System shutting down to prevent damage.");
        shutdownSystem();
        return;
    }

    // Handle the 1% to 10% range
    if (batteryPercentage > 0 && batteryPercentage <= 10) {
        batteryStatus = "Critically Low Power";
        emit lowBatteryWarning("Battery critically low: " + QString::number(batteryPercentage) + "%. Please charge.");
        emit treatmentPaused("Treatment paused due to critically low battery.");
        pauseTreatment();
    }
    // Handle the 11% to 20% range
    else if (batteryPercentage > 10 && batteryPercentage <= 20) {
        batteryStatus = "Low Power";
        emit lowBatteryWarning("Battery low: " + QString::number(batteryPercentage) + "%.");
    }
    // Battery is above 20%
    else if (batteryPercentage > 20) {
        batteryStatus = "Normal";
    }

    emit updateBatteryLabel(getBatteryInfo());


}
// Helper function to pause treatment
void AppSystem::pauseTreatment() {
    qInfo("Treatment paused due to critically low battery. Please Charge");
    emit disableTreatmentUI();
}
QString AppSystem::getBatteryInfo() const {
    // Return the current battery information as a string
    return "Battery: " + QString::number(batteryPercentage) + "% (" + batteryStatus + ")";
}

void AppSystem::shutdownSystem() {
    qInfo("Device state saved. System shutting down due to empty battery.");
    emit systemShutdown("Battery empty. All processes stopped. The system has shut down.");
    // Disable all active UI elements (handled in MainWindow)
    batteryTimer->stop();
    qInfo("All processes stopped.");
    emit disableAllUI();

}

//using namespace QtCharts;

#include "mainwindow.h";
#include "ui_mainwindow.h";
#include <QDebug>
#include "Scan.h"
#include "ui_mainwindow.h"


#include <QtCharts/QBarSet>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    appSys = new AppSystem();
    ui->setupUi(this);
    editMode = false;
    messageTimer = new QTimer(this);
    //setup signal/slot connections
    //connect(ui->measureNowButton, &QPushButton::released, this, [this]() {changeScreen(INSTRUCTIONS_SCREEN);} );
    connect(ui->install, SIGNAL(released()), this, SLOT(downloadApp()));
    connect(ui->uninstall, SIGNAL(released()), this, SLOT(uninstallApp()));
    connect(ui->toLogin, &QPushButton::released, this, [this]() {changeScreen(LOGIN_SCREEN);} );
    connect(ui->login, SIGNAL(released()), this, SLOT(login()));
    connect(ui->logout, SIGNAL(released()), this, SLOT(logout()));
    connect(ui->CreateProfile, SIGNAL(released()), this, SLOT(navigateToCreateProfile()));
    connect(ui->editProfile, &QPushButton::released, this, [this]() {changeScreen(UPDATE_SCREEN);} );
    connect(ui->save, SIGNAL(released()), this, SLOT(saveProfile()));
    connect(ui->deleteProfile, &QPushButton::released, this, [this]() {changeScreen(DELETE_SCREEN);} );
    connect(ui->profile0, &QPushButton::released, this, [this]() {deleteProfile(ui->profile0->text()) ;} );
    connect(ui->profile1, &QPushButton::released, this, [this]() {deleteProfile(ui->profile1->text()) ;} );
    connect(ui->profile2, &QPushButton::released, this, [this]() {deleteProfile(ui->profile2->text()) ;} );
    connect(ui->profile3, &QPushButton::released, this, [this]() {deleteProfile(ui->profile3->text()) ;} );
    connect(ui->profile4, &QPushButton::released, this, [this]() {deleteProfile(ui->profile4->text()) ;} );
    connect(ui->back, &QPushButton::released, this, [this]() {changeScreen(INITIAL_SCREEN);} );
    connect(ui->back_2, &QPushButton::released, this, [this]() {changeScreen(INITIAL_SCREEN);} );
    connect(appSys, &AppSystem::profileChanged, this, &MainWindow::updateProfile);
    connect(appSys, &AppSystem::profileCountChanged, this, &MainWindow::updateProfileView);
    connect(ui->measureNowButton, &QPushButton::clicked, this, &MainWindow::on_measureNowButton_clicked);
    connect(ui->startScanButton, &QPushButton::clicked, this, &MainWindow::on_startScanButton_clicked);
    connect(ui->nextPointButton, &QPushButton::clicked, this, &MainWindow::on_nextPointButton_clicked);
    connect(ui->finalizeScanButton, &QPushButton::clicked, this, &MainWindow::on_finalizeScanButton_clicked);
    connect(appSys, &AppSystem::updateBatteryLabel, this, &MainWindow::updateBatteryLabel);    
    connect(appSys, &AppSystem::lowBatteryWarning, this, &MainWindow::displayQueuedMessage);
    connect(appSys, &AppSystem::treatmentPaused, this, &MainWindow::displayQueuedMessage);
    connect(appSys, &AppSystem::treatmentStopped, this, &MainWindow::displayQueuedMessage);
    connect(appSys, &AppSystem::systemShutdown, this, &MainWindow::displayQueuedMessage);
    connect(messageTimer, &QTimer::timeout, this, &MainWindow::onMessageTimerTimeout);
    connect(appSys, &AppSystem::disableAllUI, this, &MainWindow::onDisableAllUI);
    connect(ui->install, &QPushButton::clicked, appSys, &AppSystem::onInstallButtonClicked);
    messageTimer->setInterval(1000); // 1-second intervals

    qDebug() << "Button connected";
    //connect(ui->finalizeScanButton, &QPushButton::clicked, this, &MainWindow::on_finalizeScanButton_clicked);
    connect(ui->showRecommendationsButton, &QPushButton::released, this, &MainWindow::showRecommendations);

    connect(ui->goBackToProfile, &QPushButton::released, this, [this]() {changeScreen(PROFILE_SCREEN);} );

    //Show scans
    connect(ui->viewDiagramButton, &QPushButton::released, this, &MainWindow::showDiagramForSelectedScan);
    connect(ui->explainHeartRateButton, &QPushButton::released, this, &MainWindow::showDetailedExplanation);


    // qDebug() << "Index-to-Widget Mapping in QStackedWidget:";
    // for (int i = 0; i < ui->stackedWidget->count(); ++i) {
    //     QWidget *widget = ui->stackedWidget->widget(i);
    //     QString widgetName = widget->objectName(); // Get the object name of the widget
    //     qDebug() << "Index:" << i << ", Widget Name:" << widgetName;
    // }
    changeScreen(BLANK_SCREEN);

}

MainWindow::~MainWindow(){
    delete ui;
}

//pivot to screen with index 'screen' in the ui
void MainWindow::changeScreen(int screen){
    //setup screen
    if(screen == INITIAL_SCREEN){
        ui->warning1->hide();
    }
    else if(screen == CREATE_PROFILE_SCREEN){
        ui->warning2->hide();
        ui->warning4->hide();
        editMode = false;
    }
    else if(screen == LOGIN_SCREEN){
        ui->warning3->hide();
    }
    else if(screen == UPDATE_SCREEN){
        editMode = true;
        const QString user = appSys->getcurrUser();
        Profile* p = appSys->getProfile(user);
        ui->fname->setText(p->getFirstName());
        ui->lname->setText(p->getLastName());
        ui->weight->setText(QString::number(p->getWeight()));
        ui->height->setText(QString::number(p->getHeight()));
        ui->year->setText(QString::number(p->getBirthYear()));
        ui->month->setText(QString::number(p->getBirthMonth()));
        ui->day->setText(QString::number(p->getBirthDay()));
        ui->country->setText(p->getCountry());
        ui->phoneNum->setText(QString::number(p->getPhone()));
        ui->email->setText(p->getUsername());
        ui->pass->setText(p->getPassword());
        ui->confirmPass->setText(p->getPassword());
        screen = CREATE_PROFILE_SCREEN;
    }
    else if(screen == PROFILE_SCREEN){
        updateProfile();
    }
    //change screen in ui
    ui->stackedWidget->setCurrentIndex(screen);
}

//download app and switch to the home screen
void MainWindow::downloadApp(){
    appSys->download();
    changeScreen(INITIAL_SCREEN);
}

//uninstall app and switch to the blank screen
void MainWindow::uninstallApp(){
    appSys->~AppSystem();
    changeScreen(BLANK_SCREEN);
}

//verify if the login information is correct
void MainWindow::login(){
    const QString user = ui->username->text();
    const QString password = ui->password->text();
    int res = appSys->loginSuccessful(user, password);
    //show warning if the login is unsuccessful
    if(res == false){
        ui->warning3->show();
    }
    //switch to the profile screen if it is successful
    else{
        appSys->setCurrProfile(user);
        loadHistory();
        changeScreen(PROFILE_SCREEN);
    }
    ui->username->setText("");
    ui->password->setText("");
}

//logout of the current profile and switch to the main screen
void MainWindow::logout(){
    appSys->setCurrProfile("");
    changeScreen(INITIAL_SCREEN);
}

//switch to the create profile screen
void MainWindow::navigateToCreateProfile(){
    //qDebug() << "profile count: " << appSys->getProfileCount();
    //if there are already 5 profiles, show a warning message and return
    if(appSys->getProfileCount() == MAX_PROFILES){
        ui->warning1->show();
        return;
    }
    //switch to the create profile screen
    changeScreen(CREATE_PROFILE_SCREEN);
}

//save the profile after creating or updating it
void MainWindow::saveProfile(){
    //if there is no email, show a warning message and return
    if(ui->email->text() == ""){
        ui->warning4->show();
        return;
    }

    //collect input from text fields
    const QString firstName = ui->fname->text();
    const QString lastName = ui->lname->text();
    double weight = ui->weight->text().toDouble();
    double height = ui->height->text().toDouble();
    int birthYear = ui->year->text().toInt();
    int birthMonth = ui->month->text().toInt();
    int birthDay = ui->day->text().toInt();
    const QString country = ui->country->text();
    int phone = ui->phoneNum->text().toInt();
    const QString email = ui->email->text();
    const QString password = ui->pass->text();
    const QString confirmPass = ui->confirmPass->text();
    QString gender = "";
    if(ui->male->isChecked() == true){gender = "M";}
    else if(ui->female->isChecked() == true){gender = "F";}

    //check if the password is valid
    bool res = appSys->passwordGood(password, confirmPass);
    //if the password is not valid, show a warning message and return
    if(res == false){
        ui->warning2->show();
        return;
    }
    //password is valid
    else{
        //creating a profile
        if(editMode == false){
            //create the profile
            appSys->createProfile(firstName, lastName, gender, weight, height, birthYear, birthMonth, birthDay, country, phone, email, password);
        }
        //updating a profile
        else{
            //updateProfile
            appSys->updateProfile(firstName, lastName, gender, weight, height, birthYear, birthMonth, birthDay, country, phone, email, password);
        }
        //change to the profile screen of the new or updated profile
        loadHistory();
        changeScreen(PROFILE_SCREEN);
    }
    //set ui create/update profile screen back to default
    ui->fname->setText("");
    ui->lname->setText("");
    ui->weight->setText("");
    ui->height->setText("");
    ui->year->setText("");
    ui->month->setText("");
    ui->day->setText("");
    ui->country->setText("");
    ui->phoneNum->setText("");
    ui->email->setText("");
    ui->pass->setText("");
    ui->confirmPass->setText("");
}

//update the information in the profile screen of the current profile
void MainWindow::updateProfile(){
    qInfo("in update profile");
    const QString user = appSys->getcurrUser();
    appSys->printCurrUser();
    Profile* p = appSys->getProfile(user);
    if(p->getFirstName() == ""){ui->fnameLabel->setText("N/A");}
    else{ui->fnameLabel->setText(p->getFirstName());}
    if(p->getLastName() == ""){ui->lnameLabel->setText("N/A");}
    else{ui->lnameLabel->setText(p->getLastName());}
    if(p->getGender() == ""){ui->genderLabel->setText("N/A");}
    else{ui->genderLabel->setText(p->getGender());}
    if(p->getWeight() == 0){ui->weightLabel->setText("N/A");}
    else{ui->weightLabel->setText(QString::number(p->getWeight()));}
    if(p->getHeight() == 0){ui->heightLabel->setText("N/A");}
    else{ui->heightLabel->setText(QString::number(p->getHeight()));}
    if(p->getBirthYear() == 0){ui->yearLabel->setText("");}
    else{ui->yearLabel->setText(QString::number(p->getBirthYear()));}
    if(p->getBirthMonth() == 0){ui->monthLabel->setText("");}
    else{ui->monthLabel->setText(QString::number(p->getBirthMonth()));}
    if(p->getBirthDay() == 0){ui->dayLabel->setText("");}
    else{ui->dayLabel->setText(QString::number(p->getBirthDay()));}
    if(p->getCountry() == ""){ui->countryLabel->setText("N/A");}
    else{ui->countryLabel->setText(p->getCountry());}
    if(p->getPhone() == 0){ui->phoneLabel->setText("N/A");}
    else{ui->phoneLabel->setText(QString::number(p->getPhone()));}
    if(p->getUsername() == ""){ui->emailLabel->setText("N/A");}
    else{ui->emailLabel->setText(p->getUsername());}
    if(p->getPassword() == ""){ui->passLabel->setText("N/A");}
    else{ui->passLabel->setText(p->getPassword());}
}

//delete the profile with the username 'user'
void MainWindow::deleteProfile(const QString& user){
    //display a textbox to confirm delete
    QString question = QString("Delete profile for user %1?").arg(user);
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion", question, QMessageBox::Yes | QMessageBox::Cancel);
    //if user confirms delete, delete the profile
    if (reply == QMessageBox::Yes) {
        appSys->removeProfile(user);
    }
    //if the user cancels delete, return
    else {
        return;
    }
}

//update the delete profile screen
void MainWindow::updateProfileView(){
    qInfo("in updateProfileView");
    Profile* p = nullptr;
    QString widgetName;
    ui->profile0->setText("Empty");
    ui->profile1->setText("Empty");
    ui->profile2->setText("Empty");
    ui->profile3->setText("Empty");
    ui->profile4->setText("Empty");
    for(int i = 0; i<appSys->getProfileCount(); i++){
        p = appSys->getProfileByIndex(i);
        //qDebug() << (p==nullptr);
        if(p != nullptr){
            widgetName = "profile" + QString::number(i);
            QPushButton *button = this->findChild<QPushButton *>(widgetName);
            button->setText(p->getUsername());
        }
    }
}

void MainWindow::loadHistory() {

    ui->scanList->clear();

    for(int i = 0; i < appSys->getHistory()->getScanCount(); i++){
        Scan* s = appSys->getHistory()->selectScan(i);
        ui->scanList->addItem(QString("Scan %1: %2").arg(i).arg(s->notes));
    }

}

void MainWindow::showDiagramForSelectedScan() {
    int index = ui->scanList->currentRow();
    if(index < 0) {
        QMessageBox::warning(this, "No Selection", "Please click a scan first.");
        return;
    }
    currentScan = appSys->getHistory()->selectScan(index);
    if(!currentScan) {
        QMessageBox::warning(this, "Error", "Unable to retrieve selected scan.");
        return;
    }

    populateDiagramScreen(currentScan);
    changeScreen(DIAGRAM_SCREEN);
}



void MainWindow::populateDiagramScreen(Scan* scan) {
    if(!currentScan) return;
    populateIndicatorsScreen(currentScan);

    ui->chartView->setMinimumSize(500, 400);
    //Create bar sets
    QBarSet *heartRateSet = new QBarSet("Heart Rate");
    QBarSet *bpLeftSet = new QBarSet("BP Left Hand");
    QBarSet *bpRightSet = new QBarSet("BP Right Hand");

    //Add values
    *heartRateSet << scan->heartRate;
    *bpLeftSet << scan->bpLeftHand;
    *bpRightSet << scan->bpRightHand;

    //Create a bar series
    QBarSeries *series = new QBarSeries();
    series->append(heartRateSet);
    series->append(bpLeftSet);
    series->append(bpRightSet);

    //Create the chart
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Health Metrics");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    //Customize axes
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append("Metrics");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Values");
    axisY->setRange(0, 200); //Adjust the range as needed
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    //Set chart
    ui->chartView->setChart(chart);
    ui->chartView->setRenderHint(QPainter::Antialiasing);
}

void MainWindow::populateIndicatorsScreen(Scan* scan) {
    QString feelingText;
    switch(scan->overallFeeling) {
        case 1: feelingText = "Low Energy"; break;
        case 2: feelingText = "Moderate Energy"; break;
        case 3: feelingText = "High Energy"; break;
        default: feelingText = "N/A"; break;
    }
    ui->overallFeelingLabel->setText(feelingText);

    ui->emotionalStateLabel->setText(scan->emotionalState);
}

void MainWindow::showDetailedExplanation() {
    QString explanation =
        "Explanation:\n\n"
        "Heart Rate: Heart beats per a minute, shows how healthy your cardiovascular system is!"
        "Normal heart rate: 60 to 100 bpm. /n/n"
        "Blood Pressure (Left and Right Hand): Measures the force of blood as is flows through your arteries in the left hand. "
        "Consists of the systolic (upper number) and diastolic (lower number). "
        "Normal blood pressure: ~120/80 mmHg.\n\n"
        "Consistentsy of blood preassure on both sides is crucial.\n\n"
        "Overall Feeling: Energy levels and general well-being. "
        "Energy levels can be from 'Low Energy' to 'High Energy.'\n\n"
         "Emotional State: Your mood and psychological state";

    QMessageBox::information(this, "Detailed Explanation", explanation);
}

void MainWindow::showRecommendations() {
    int index = ui->scanList->currentRow();
    if (index < 0) {
        QMessageBox::warning(this, "No Selection", "Please select a scan first.");
        return;
    }

    Scan* selectedScan = appSys->getHistory()->selectScan(index);
    if(!selectedScan) {
        QMessageBox::warning(this, "Error", "No valid scan data found. Please perform a scan first.");
        return;
    }

    if (appSys->getcurrUser().isEmpty()) {
        QMessageBox::information(this, "Not Logged In", "Please log in to view recommendations.");
        return;
    }

    QString recommendations = selectedScan->getRecommendations();

    QMessageBox::information(this, "Recommendations", recommendations);
}


void MainWindow::on_measureNowButton_clicked() {

    connect(ui->measureNowButton, &QPushButton::clicked, this, &MainWindow::on_measureNowButton_clicked);
    qInfo("on_measureNowButton_clicked???");
    changeScreen(INSTRUCTIONS_SCREEN);
    currentScan->initializeScan();
    ui->instructionLabel->setText("Please follow the instructions to start the health scan.");



}


void MainWindow::on_startScanButton_clicked() {
    qInfo("on_startScanButton_clicked???");
    // Begin the scan
    QString currentProfile = appSys->getcurrUser(); // Assuming this function exists
    currentScan->startMetering(currentProfile);
    ui->instructionLabel->setText("Place the device on the first point and press 'Next'.");
    ui->nextPointButton->setEnabled(true);
}

void MainWindow::on_nextPointButton_clicked() {
    qInfo("on_nextPointButton_clicked???");
    static int currentPoint = 0;

    currentScan->collectDataPoint(currentPoint);
    currentPoint++;

    if (currentPoint >= 24) {
        ui->nextPointButton->setEnabled(false);
        ui->finalizeScanButton->setEnabled(true);
        ui->instructionLabel->setText(
            "Scan completed. Please finalize to process the collected data."
            );
    } else {
        QString instructions = QString(
                                   "Step %1:\n"
                                   "1. Select 'Measure Now' from the app menu.\n"
                                   "2. Hold the RaDoTech device as instructed.\n"
                                   "3. Spray water on the skin areas to be scanned.\n"
                                   "4. Press 'Close' to confirm readiness.\n"
                                   "5. Press 'Start Metering' and choose the correct user profile.\n"
                                   "6. Place the device on point %2 and ensure proper contact.\n"
                                   "7. Wait for two beeps, then lift the device.\n"
                                   "8. Move to the next point and repeat until all points are scanned.\n"
                                   ).arg(currentPoint).arg(currentPoint + 1);

        ui->instructionLabel->setText(instructions);
    }
}



void MainWindow::on_finalizeScanButton_clicked() {
    qInfo("on_finalizeScanButton_clicked???");
    currentScan->finalizeScan();
    QVector<double> metrics = currentScan->getCollectedMetrics();

    for (int i = 0; i < metrics.size(); ++i) {
        qDebug() << "Point" << i + 1 << ":" << metrics[i];
    }

    Scan* randomScan = new Scan();
    randomScan->completeScan();
    appSys->history->addScan(randomScan);

    loadHistory();
    changeScreen(PROFILE_SCREEN);
    disconnect(ui->finalizeScanButton, &QPushButton::clicked, this, &MainWindow::on_measureNowButton_clicked);

}



//Battery Display code begins from here
//Update all the battery labels on differennt sreeen
void MainWindow::updateAllBatteryLabels(const QString &info)
{
    QList<QLabel *> labels = this->findChildren<QLabel *>(QRegularExpression("^BatteryLabel.*"));
    for (QLabel *label : labels) {
        label->setText(info);
    }
}
//Update the battery level
void MainWindow::updateBatteryLabel(const QString &info)
{
    updateAllBatteryLabels(info);  // Update all battery labels with the same signal
}

//Handle low battery warning
void MainWindow::handleLowBatteryWarning()
{
    statusBar()->showMessage("Warning: Battery is low. Please charge your device.", 5000);  // 5000 ms = 5 seconds
}

//Display different battery low messages, one after  the other
void MainWindow::displayQueuedMessage(const QString &message) {
    messageQueue.enqueue(message);
    if (!isMessageDisplayed) {
        processNextMessage();
    }
}

//Process the messages on the ui
void MainWindow::processNextMessage() {
    if (!messageQueue.isEmpty()) {
        isMessageDisplayed = true;
        QString message = messageQueue.dequeue();
        statusBar()->showMessage(message, 2000);
        messageTimer->start(); // Start the timer
    } else {
        isMessageDisplayed = false;
    }
}
void MainWindow::onMessageTimerTimeout() {
    messageTimer->stop();
    processNextMessage();
}
//Disable UI when battery at 0%
void MainWindow::onDisableAllUI() {
    this->setEnabled(false);
    statusBar()->showMessage("System shutting down. All UI elements disabled.", 5000);
}

void MainWindow::test(){
    qInfo("test works???");
}

#include "Profile.h"
#include <QDebug>

Profile::Profile(const QString& fname, const QString& lname, const QString& gender, double weight, double height, int birthYear, int birthMonth, int birthDay, const QString& country,int phone, const QString& email, const QString& password) :
    firstName(fname), lastName(lname), gender(gender), weight(weight), height(height), birthYear(birthYear), birthMonth(birthMonth), birthDay(birthDay), country(country), phone(phone), email(email), password(password){
}

Profile::~Profile(){}

void Profile::printProfile() {
    qDebug() << "Profile Details:";
    qDebug() << "Name: " << firstName << lastName;
    qDebug() << "Weight: " << weight << "kg";
    qDebug() << "Height: " << height << "m";
    qDebug() << "Date of Birth: " << birthYear << "-" << birthMonth << "-" << birthDay;
    qDebug() << "Country: " << country;
    qDebug() << "Phone: " << phone;
    qDebug() << "Email: " << email;
    qDebug() << "Password: " << password; 
}


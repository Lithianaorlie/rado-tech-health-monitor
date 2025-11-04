#ifndef PROFILE_H
#define PROFILE_H
#include <QCoreApplication>

class Profile{   
    public:
        Profile(const QString& fname, const QString& lname, const QString& gender, double weight, double height,
                int birthYear, int birthMonth, int birthDay, const QString& country,
                int phone, const QString& email, const QString& password);
        ~Profile();
        const QString getFirstName(){return firstName;}
        const QString getLastName(){return lastName;}
        const QString getGender(){return gender;}
        double getWeight(){return weight;}
        double getHeight(){return height;}
        int getBirthYear(){return birthYear;}
        int getBirthMonth(){return birthMonth;}
        int getBirthDay(){return birthDay;}
        const QString getCountry(){return country;}
        int getPhone(){return phone;}
        const QString getUsername() const {return email;}
        const QString getPassword() const {return password;}
        void setFirstName(const QString& fname){firstName = fname;}
        void setLastName(const QString& lname){lastName = lname;}
        void setGender(const QString& g){gender = g;}
        void setWeight(double w){weight = w;}
        void setHeight(double h){height = h;}
        void setBirthYear(int y){birthYear = y;}
        void setBirthMonth(int m){birthMonth = m;}
        void setBirthDay(int d){birthDay = d;}
        void setCountry(const QString& c){country = c;}
        void setPhone(int phoneNum){phone = phoneNum;}
        void setEmail(const QString& e){email = e;}
        void setPassword(const QString& pass){password = pass;}
        void printProfile();

    private:
        QString firstName;
        QString lastName;
        QString gender;
        double weight;
        double height;
        int birthYear;
        int birthMonth;
        int birthDay;
        QString country;
        int phone;
        QString email;
        QString password;
};

#endif // PROFILE_H

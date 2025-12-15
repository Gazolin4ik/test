#include <iostream>
#include <string>

using namespace std;

class Phone {
    string data;
public:
    Phone() {
        data = "";
    }
    string aboutPhone() {
        return data;
    }
    void appendData(string str) {
        data += str;
    }
};

class IDeveloper {
public:
    virtual void createDisplay() = 0;
    virtual void createBox() = 0;
    virtual void systemInstall() = 0;

    virtual Phone* getPhone() = 0;
};

class IphoneDeveloper : public IDeveloper {
    Phone* phone;
public:
    IphoneDeveloper() {
        phone = new Phone();
    }
    ~IphoneDeveloper() {
        delete phone;
    }

    void createDisplay() override {
        phone->appendData("Произведён дисплей Iphone 13 Pro Max;\n");        
    }
    void createBox() override {
        phone->appendData("Произведена корпус Iphone 13 Pro Max;\n");
    }
    void systemInstall() override {
        phone->appendData("Установлена система IOS 26.01;\n");
    }

    Phone* getPhone() override {
        return phone;
    }
};

class AndroidDeveloper : public IDeveloper {
    Phone* phone;
public:
    AndroidDeveloper() {
        phone = new Phone();
    }
    ~AndroidDeveloper() {
        delete phone;
    }

    void createDisplay() override {
        phone->appendData("Произведён дисплей Xiaomi Redmi Poco X3 Turbo;\n");
    }
    void createBox() override {
        phone->appendData("Произведён корпус Xiaomi Redmi Poco X3 Turbo;\n");
    }
    void systemInstall() override {
        phone->appendData("Установлена система Android\n");
    }

    Phone* getPhone() override {
        return phone;
    }
};

class Director {
    IDeveloper* developer;
public:
    Director(IDeveloper* dev) : developer(dev) {}

    void setDeveloper(IDeveloper* dev) {
        developer = dev;
    }

    Phone* MountOnlyPhone() {
        developer->createBox();
        developer->createDisplay();
        return developer->getPhone();
    }

    Phone* MountFullPhone() {
        developer->createBox();
        developer->createDisplay();
        developer->systemInstall();
        return developer->getPhone();
    }
};



int main () {
    setlocale(LC_ALL, "rus");

    IDeveloper* androidDev = new AndroidDeveloper();
    Director director(androidDev);

    Phone* xiaomi = director.MountFullPhone();
    cout << xiaomi->aboutPhone() << endl;

    IDeveloper* iphoneDev = new IphoneDeveloper();
    Director topchel(iphoneDev);

    Phone* iphone = topchel.MountOnlyPhone();
    cout << iphone->aboutPhone() << endl;
}
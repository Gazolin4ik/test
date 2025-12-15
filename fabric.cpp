#include <iostream>

using namespace std;

class Iproduction {
public:
    virtual void release() = 0;
};

class Car : public Iproduction {
public:
    void release() override {
        cout << "Выпущен новый легковой автомобиль" << endl;
    }
};

class Truck : public Iproduction {
public:
    void release() override {
        cout << "Выпущен новый грузовой автомобиль" << endl;
    }
};

class IWorkShop {
public:
    virtual Iproduction* create() = 0;
};

class CarWorkShop : public IWorkShop {
public:
    Iproduction* create() override {
        return new Car();
    }
};

class TruckWorkShop : public IWorkShop {
public:
    Iproduction* create() override {
        return new Truck();
    }
};

int main () {
    setlocale(LC_ALL, "rus");

    IWorkShop* creator = new CarWorkShop();

    Iproduction* car = creator->create();

    creator = new TruckWorkShop();

    Iproduction* truck = creator->create();

    car->release();
    truck->release();
}
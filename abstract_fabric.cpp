#include <iostream>

using namespace std;

class Iengine {
public:
    virtual void releaseEngine() = 0;
};

class JapaneseEngine : public Iengine {
public:
    void releaseEngine() override {
        cout << "Японский движок" << endl;
    }
};

class RussianEngine : public Iengine {
public:
    void releaseEngine() override {
        cout << "Русский движок" << endl;
    }
};

class Icar {
public:
    virtual void releaseCar(Iengine* engine) = 0;
};

class JapaneseCar : public Icar {
public:
    void releaseCar(Iengine* engine) override {
        cout << "собрали японское авто: ";
        engine->releaseEngine();
    }
};

class RussianCar : public Icar {
public:
    void releaseCar(Iengine* engine) override {
        cout << "собрали русское авто: ";
        engine->releaseEngine();
    }
};

class Ifactory {
public:
    virtual Iengine* createEngine() = 0;
    virtual Icar* createCar() = 0;
};

class JapaneseFactory : public Ifactory {
public:
    Iengine* createEngine() override {
        return new JapaneseEngine();
    }
    Icar* createCar() override {
        return new JapaneseCar();
    }
};

class RussianFactory : public Ifactory {
public:
    Iengine* createEngine() override {
        return new RussianEngine();
    }
    Icar* createCar() override {
        return new RussianCar();
    }
};

int main() {
    setlocale(LC_ALL, "rus");

    Ifactory* Jfactory = new JapaneseFactory();
    Iengine* Jengine = Jfactory->createEngine();
    Icar* Jcar = Jfactory->createCar();

    Jcar->releaseCar(Jengine);

    Ifactory* Rfactory = new RussianFactory();
    Iengine* Rengine = Rfactory->createEngine();
    Icar* Rcar = Rfactory->createCar();

    Rcar->releaseCar(Rengine);

    //Rfactory->releaseEngine();
    //Rfactory->releaseCar();
}
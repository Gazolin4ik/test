#include <iostream>

using namespace std;

class Scales {
public:
    virtual float* getWeight() = 0;
    virtual ~Scales() {}
};

class RussianScales : public Scales {
private:
    float* curentWeight;
public:
    RussianScales(float* cw) : curentWeight(cw) {}

    float* getWeight() override {
        return curentWeight;
    }

    ~RussianScales() override {
        delete curentWeight;
    }
};

class BritishScales {
private:
    float* curentWeight;
public:
    BritishScales(float* cw) : curentWeight(cw) {}
    ~BritishScales() { delete curentWeight; }
    float* getWeight() {
        return curentWeight;
    }
};

class AdapterForBritishScales : public Scales {
private:
    BritishScales* britishScales;
    float* cw;
public:
    AdapterForBritishScales(BritishScales* bs) : britishScales(bs), cw(0) {

    }
    ~AdapterForBritishScales() {
        delete britishScales;
        delete cw;
    }

    float* getWeight() override {
        cw = britishScales->getWeight();
        *cw = *cw * 0.453;
        return cw;
    }

};

int main() {
    //setlocale(LC_ALL, "rus")

    float kg = 55.0;
    float lb = 55.0;

    Scales* rScales = new RussianScales(&kg);
    Scales* bScales = new AdapterForBritishScales(new BritishScales(&lb));

    cout << *rScales->getWeight() << endl;
    cout << *bScales->getWeight() << endl;
}
#include <iostream>

using namespace std;

class Processor {
public:
    virtual void process() = 0;
};

class Transmitter : public Processor {
private:
    string data;
public:
    Transmitter(string d) : data(d) {}
    
    void process() override {
        cout << "Данные " << data << " Переданы по каналу связи" << endl;
    }
};

class Shell : public Processor {
protected:
    Processor* processor;
public:
    Shell(Processor* pr): processor(pr) {}

    void process() override {
        processor->process();
    }
};

class HammingCoder : public Shell {
public:
    HammingCoder(Processor* pr) : Shell(pr) {}

    void process() override {
        cout << "Наложен помехоустойчивый код Хамминга->" << endl;
        processor->process();
    }
};

class Encryptor : public Shell {
public:
    Encryptor(Processor* pr) : Shell(pr) {}

    void process() override {
        cout << "Шифрование данных->" << endl;
        processor->process(); 
    }
};

int main() {
    setlocale(LC_ALL, "rus");

    Processor* transmitter = new Transmitter("1234567");
    transmitter->process();
    cout << endl;

    Shell* hammingCoder = new HammingCoder(transmitter);
    hammingCoder->process();
    cout << endl;

    Shell* encryptor = new Encryptor(hammingCoder);
    encryptor->process();
}
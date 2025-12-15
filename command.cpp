#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class ICommand {
public:
    virtual void positive() = 0;
    virtual void negative() = 0;
};

class Conveyor {
public:
    void on() {
        cout << "Конвейер запущен" << endl;
    }
    void off() {
        cout << "Конвейер остановлен" << endl;
    }
    void speedIncrease() {
        cout << "Увеличена скорость конвейера" << endl;
    }
    void speedDecrease() {
        cout << "Снижена скорость конвейера" << endl;
    }
};

class conveyorWorkCommand : public ICommand {
private:
    Conveyor* conveyor;
public:
    conveyorWorkCommand(Conveyor* _conveyor) : conveyor(_conveyor) {}
    void positive() override {
        conveyor->on();
    }
    void negative() override {
        conveyor->off();
    }
};

class conveyorAdjustCommand : public ICommand {
private:
    Conveyor* conveyor;
public:
    conveyorAdjustCommand(Conveyor* _conveyor) : conveyor(_conveyor) {}
    void positive() override {
        conveyor->speedIncrease();
    }
    void negative() override {
        conveyor->speedDecrease();
    }
};

class Multupult {
private:
    vector<ICommand*> commands;
    stack<ICommand*> history;
public:
    Multupult() {
        commands.resize(2);
    }
    void setCommand(int button, ICommand* command) {
        commands[button] = command;
    }

    void pressOn(int button) {
        commands[button]->positive();
        history.push(commands[button]);
    }
    void pressCancel() {
        if (!history.empty()) {
            history.top()->negative();
            history.pop();
        }
    }
};

int main() {
    setlocale(LC_ALL, "rus");

    Conveyor* conveyor = new Conveyor();

    Multupult* multipult = new Multupult();
    multipult->setCommand(0, new conveyorWorkCommand(conveyor));
    multipult->setCommand(1, new conveyorAdjustCommand(conveyor));

    multipult->pressOn(0);
    multipult->pressOn(1);
    multipult->pressCancel();
    multipult->pressCancel();
}
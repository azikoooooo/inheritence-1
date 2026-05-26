#include <iostream>

using namespace std;


class Engine {
private:
    char engine_no[20];
    char company[20];
    double volume;

public:
    Engine() { volume = 0.0; engine_no[0] = '\0'; company[0] = '\0'; }
    Engine(const char* no, const char* comp, double vol) {
        setNo(no);
        setCompany(comp);
        volume = vol;
    }

    void setNo(const char* no) {
        int i = 0;
        while (no[i] != '\0' && i < 19) { engine_no[i] = no[i]; i++; }
        engine_no[i] = '\0';
    }

    void setCompany(const char* comp) {
        int i = 0;
        while (comp[i] != '\0' && i < 19) { company[i] = comp[i]; i++; }
        company[i] = '\0';
    }

    void show() {
        cout << "Muherrik: " << engine_no << " | " << company << " | " << volume << endl;
    }
};


class Vehicle {
public:
    int id;
    char model[30];
    char vendor[30];
    Engine engine;
    static int staticId;

    Vehicle() { id = ++staticId; model[0] = '\0'; vendor[0] = '\0'; }
    Vehicle(const char* md, const char* vn, Engine en) {
        id = ++staticId;
        setModel(md);
        setVendor(vn);
        engine = en;
    }

    void setModel(const char* md) {
        int i = 0;
        while (md[i] != '\0' && i < 29) { model[i] = md[i]; i++; }
        model[i] = '\0';
    }

    void setVendor(const char* vn) {
        int i = 0;
        while (vn[i] != '\0' && i < 29) { vendor[i] = vn[i]; i++; }
        vendor[i] = '\0';
    }

    void showBase() {
        cout << "ID: " << id << " | " << vendor << " " << model << endl;
        engine.show();
    }
};

int Vehicle::staticId = 0;


class Car : public Vehicle {
public:
    bool hasSpoiler;
    Car() : Vehicle() { hasSpoiler = false; }
    Car(const char* md, const char* vn, Engine en, bool s) : Vehicle(md, vn, en) { hasSpoiler = s; }
    void show() { showBase(); cout << "Spoyler: " << (hasSpoiler ? "Var" : "Yoxdur") << endl; }
};

class Ship : public Vehicle {
public:
    bool hasSail;
    Ship() : Vehicle() { hasSail = false; }
    Ship(const char* md, const char* vn, Engine en, bool s) : Vehicle(md, vn, en) { hasSail = s; }
    void show() { showBase(); cout << "Yelken: " << (hasSail ? "Var" : "Yoxdur") << endl; }
};

class Airplane : public Vehicle {
public:
    int engineCount;
    int capacity;
    Airplane() : Vehicle() { engineCount = 0; capacity = 0; }
    Airplane(const char* md, const char* vn, Engine en, int ec, int cap) : Vehicle(md, vn, en) {
        engineCount = ec;
        capacity = cap;
    }
    void show() { showBase(); cout << "Muherrik: " << engineCount << " | Tutum: " << capacity << endl; }
};


template<typename T>
class MyStack {
    T items[10];
    int count = 0;
public:
    void push(T item) { if (count < 10) items[count++] = item; }
    void showAll() {
        for (int i = 0; i < count; i++) {
            items[i].show();
            cout << "*-*-*-*-*-*-*-*-*" << endl;
        }
    }
};

int main() {
    Engine e1("M3", "BMW", 3.2);
    Car c1("320D", "BMW", e1, true);

    MyStack<Car> carStack;
    carStack.push(c1);

    cout << "*-* MASINLAR *-*" << endl;
    carStack.showAll();

}
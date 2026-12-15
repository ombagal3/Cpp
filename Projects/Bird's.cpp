#include <iostream>
using namespace std;

// Abstract base class
class Animal {
public:
    // Pure virtual functions
    virtual void sound() const = 0;
    virtual void move() const = 0;

    // Virtual destructor ensures proper cleanup of derived objects
    virtual ~Animal() {}
};

class Dog : public Animal {
public:
    void sound() const override {
        cout << "Dog: Woof! Woof!" << endl;
    }

    void move() const override {
        cout << "Dog: Runs on four legs." << endl;
    }
};

class Bird : public Animal {
public:
    void sound() const override {
        cout << "Bird: Chirp! Tweet!" << endl;
    }

    void move() const override {
        cout << "Bird: Flies through the sky." << endl;
    }
};

int main() {
    const int COUNT = 2;
    Animal* animals[COUNT];

    animals[0] = new Dog();
    animals[1] = new Bird();

    for (int i = 0; i < COUNT; ++i) {
        animals[i]->sound();
        animals[i]->move();
        cout << "---" << endl;
    }

    for (int i = 0; i < COUNT; ++i) {
        delete animals[i];
    }

    return 0;
}
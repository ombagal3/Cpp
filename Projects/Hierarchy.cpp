#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Shape {
private:
    string color;
    double area;

protected:
    void setArea(double a) {
        area = a;
    }

public:
    Shape() : color("Uncolored"), area(0.0) {}

    void setColor(const string& c) {
        color = c;
    }

    string getColor() const {
        return color;
    }

    double getArea() const {
        return area;
    }

    virtual void calculateArea() = 0;

    // Virtual function for runtime polymorphism
    virtual void display() const {
        cout << "Shape Color: " << color << ", Area: " << area << endl;
    }

    virtual ~Shape() {}
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r, const string& c) : radius(r) {
        setColor(c);
    }

    void calculateArea() override {
        setArea(M_PI * radius * radius);
    }

    void display() const override {
        cout << "[Circle] Color: " << getColor()
             << " | Radius: " << radius
             << " | Area: " << getArea() << endl;
    }
};

class Rectangle : public Shape {
private:
    double length;
    double width;

public:
    Rectangle(double l, double w, const string& c) : length(l), width(w) {
        setColor(c);
    }

    void calculateArea() override {
        setArea(length * width);
    }

    void display() const override {
        cout << "[Rectangle] Color: " << getColor()
             << " | Dimensions: " << length << "x" << width
             << " | Area: " << getArea() << endl;
    }
};

int main() {
    const int SIZE = 3;
    Shape* shapes[SIZE];

    shapes[0] = new Circle(3.0, "Green");
    shapes[1] = new Rectangle(5.0, 8.0, "Yellow");
    shapes[2] = new Circle(7.2, "Purple");

    // Polymorphic calls via base class pointers
    for (int i = 0; i < SIZE; ++i) {
        shapes[i]->calculateArea();
        shapes[i]->display();
    }

    // Clean up dynamically allocated memory
    for (int i = 0; i < SIZE; ++i) {
        delete shapes[i];
    }

    return 0;
}
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Shape {
private:
    string color;
    double area;

protected:
    // Protected helper so derived classes can update the private area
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

    // Pure virtual function enforces abstraction
    virtual void calculateArea() = 0;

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
};

int main() {
    Circle c(5.0, "Red");
    Rectangle r(4.0, 6.0, "Blue");

    c.calculateArea();
    r.calculateArea();

    cout << "Circle (" << c.getColor() << ") Area: " << c.getArea() << endl;
    cout << "Rectangle (" << r.getColor() << ") Area: " << r.getArea() << endl;

    return 0;
}
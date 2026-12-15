#include <iostream>
using namespace std;

class Rectangle {
private:
    double length;
    double width;

public:
  
    void setLength(double l) {
        length = (l > 0) ? l : 0;
    }

    void setWidth(double w) {
        width = (w > 0) ? w : 0;
    }


    double getLength() const {
        return length;
    }

    double getWidth() const {
        return width;
    }

  
    double calculateArea() const {
        return length * width;
    }
};

int main() {
    Rectangle rect;
    rect.setLength(10.5);
    rect.setWidth(4.0);

    cout << "Length: " << rect.getLength() << endl;
    cout << "Width: " << rect.getWidth() << endl;
    cout << "Area: " << rect.calculateArea() << endl;

    return 0;
}

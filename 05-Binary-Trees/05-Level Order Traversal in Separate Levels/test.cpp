#include <iostream>
using namespace std;

class Shape
{
public:
    virtual void calculateArea() = 0;
};

class Circle : public Shape
{
public:
    void calculateArea() override
    {
        int radius = 5;
        cout << "Circle area: "
             << 3.14 * radius * radius << endl;
    }
};

class Rectangle : public Shape
{
public:
    void calculateArea() override
    {
        int length = 10;
        int width = 5;

        cout << "Rectangle area: "
             << length * width << endl;
    }
};
class Square : public Shape
{
public:
    void calculateArea() override
    {
        int length = 10;
        cout << "Square Area:" << length * length << endl;
    }
};

int main()
{
    Circle c;
    Rectangle r;
    Square s;

    c.calculateArea();
    r.calculateArea();
    s.calculateArea();

    return 0;
}
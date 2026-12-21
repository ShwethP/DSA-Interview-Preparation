#include <iostream>
using namespace std;

class Animal
{
public:
    void eat()
    {
        cout << "Animal is eating" << endl;
    }

protected:
    void howl()
    {
        cout << "we howl here" << endl;
    }
};

class Dog : public Animal
{
public:
    void bark()
    {
        cout << "Dog is barking" << endl;
    }
};

class Cat : public Animal
{
public:
    void meow()
    {
        howl();
        cout << "cat meowssss!" << endl;
    }
};
int main()
{
    Dog d;
    Cat c;

    d.eat();
    c.eat();
    d.bark();
    c.meow();
    // c.bark();

    return 0;
}
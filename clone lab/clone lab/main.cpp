//
//  main.cpp
//  clone lab
//
//  Created by Marina Balamoon on 5/2/26.
//

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Person {
private:
    string* name;
    int* height;
    int* age;
    int copyDepth;

    void change() {
        *name = "Deformed_" + *name;
        *height = *height - 5;
        *age = *age + 3;
    }

    bool deform() {
        int chance = copyDepth * 10;

        if (chance > 100) {
            chance = 100;
        }

        int randomNumber = rand() % 100 + 1;

        return randomNumber <= chance;
    }

public:
    Person(string name_, double height_, int age_) {
        name = new string;
        height = new int;
        age = new int;

        *name = name_;
        *height = height_;
        *age = age_;

        copyDepth = 0;
    }

    Person(const Person& other) {
        name = new string;
        height = new int;
        age = new int;

        *name = *other.name;
        *height = *other.height;
        *age = *other.age;

        copyDepth = other.copyDepth + 1;

        if (deform()) {
            change();
        }
    }

    void operator=(const Person& other) {
        if (this == &other) {
            return;
        }

        delete name;
        delete height;
        delete age;

        name = new string;
        height = new int;
        age = new int;

        *name = *other.name;
        *height = *other.height;
        *age = *other.age;

        copyDepth = other.copyDepth + 1;

        if (deform()) {
            change();
        }
    }

    ~Person() {
        delete name;
        delete height;
        delete age;
    }

    void print() {
        cout << "Name: " << *name << endl;
        cout << "Height: " << *height << endl;
        cout << "Age: " << *age << endl;
        cout << "Copy Depth: " << copyDepth << endl;
        cout << endl;
    }
};

int main() {
    srand(time(0));

    Person p1("Name", 65, 19);

    Person p2 = Person(p1);
    Person p3 = Person(p2);
    Person p4 = Person(p3);

    Person p5("Temporary", 50, 1);
    p5 = p4;

    p1.print();
    p2.print();
    p3.print();
    p4.print();
    p5.print();
}

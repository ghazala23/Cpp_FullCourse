#include <iostream>
#include <limits>
#include <string>
using namespace std;        
int main() {
    cout << "Types of variables in C++ include:" << endl;
    cout << "1. int: used to store integer values (whole numbers).   "<<endl;
    cout << "2. float: used to store decimal values (floating-point numbers)." << endl;
    cout << "3. double: used to store larger decimal values (double-precision floating-point numbers)." << endl;
    cout << "4. char: used to store single characters." << endl;
    cout << "5. bool: used to store boolean values (true or false)." << endl;
    cout << "6. string: used to store sequences of characters (text)." << endl;
    cout << "7. void: used to indicate that a function does not return a value." << endl;

    int age = 20;
    float height = 5.9;
    double salary = 50000.0;
    char grade = 'A';
    string name = "John Doe";
    bool isStudent = true;

    cout << "Age: " << age << endl;
    cout << "Height: " << height << endl;
    cout << "Salary: " << salary << endl;
    cout << "Grade: " << grade << endl;
    cout << "Name: " << name << endl;
    cout << "Is Student: " << isStudent << endl;
}
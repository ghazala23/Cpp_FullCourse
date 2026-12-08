#include <iostream>
using namespace std;

int main()
{
    // Normal variable
    int age = 26;
    age = 27;

    cout << "Updated age: " << age << endl;

    // Constant variable
    const double PI = 3.14159;

    cout << "Value of PI: " << PI << endl;

    // PI = 3.14;  // Error: cannot change a const variable

    return 0;
}
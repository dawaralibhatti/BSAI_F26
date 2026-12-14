#include <iostream>
using namespace std;

int main()
{
    int salaries[6];

    cout << "Enter salaries of 6 employees:" << endl;
    cout << "Employee 1: ";
    cin >> salaries[0];
    cout << "Employee 2: ";
    cin >> salaries[1];
    cout << "Employee 3: ";
    cin >> salaries[2];
    cout << "Employee 4: ";
    cin >> salaries[3];
    cout << "Employee 5: ";
    cin >> salaries[4];
    cout << "Employee 6: ";
    cin >> salaries[5];

    cout << endl << "Salaries of employees:" << endl;
    cout << "Employee 1: " << salaries[0] << endl;
    cout << "Employee 2: " << salaries[1] << endl;
    cout << "Employee 3: " << salaries[2] << endl;
    cout << "Employee 4: " << salaries[3] << endl;
    cout << "Employee 5: " << salaries[4] << endl;
    cout << "Employee 6: " << salaries[5] << endl;

    return 0;
}

#include <iostream>
using namespace std;

int main()
{
    int marks[10];
    int total = 0;

    cout << "Enter quiz marks of 10 students:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << "Student " << (i + 1) << ": ";
        cin >> marks[i];
    }

    for (int i = 0; i < 10; i++)
    {
        total = total + marks[i];
    }

    double average = total / 10.0;

    cout << endl << "Total marks: " << total << endl;
    cout << "Average marks: " << average << endl;

    return 0;
}

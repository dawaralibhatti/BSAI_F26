// MCQ Test System (Main Menu)
// Dawar Ali Bhatti (82817)

#include <iostream>
using namespace std;

int main() 
{
    int choice;

    do 
    {
        cout << "\n===== MCQ TEST SYSTEM =====\n";
        cout << "1. Teacher login\n";
        cout << "2. Student: take test\n";
        cout << "3. View results\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) 
        {
        case 1:
            cout << "Opening teacher login...\n";
            break;
        case 2:
            cout << "Opening student test...\n";
            break;
        case 3:
            cout << "Opening results...\n";
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Enter 0, 1, 2 or 3.\n";
        }
    } 
    while (choice != 0);

    return 0;
}
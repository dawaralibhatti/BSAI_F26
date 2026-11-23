#include<iostream>
using namespace std;

int main()
{
    int num[10], rev[10];
    int choice;

    for (int i = 0; i < 10; i++)
    {
        cout << "Enter number at index " << i << ": ";
        cin >> num[i];
    }

    do
    {
        cout << "\n----- MENU -----\n";
        cout << "1. Search for an element\n";
        cout << "2. Update an element\n";
        cout << "3. Reverse the array\n";
        cout << "4. Display the array\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int y;
            int count = 0;
            cout << "Enter number to search: ";
            cin >> y;
            for (int i = 0; i < 10; i++)
            {
                if (num[i] == y)
                {
                    cout << y << " found at index " << i << endl;
                    count++;
                }
            }
            if (count == 0)
            {
                cout << y << " is not in the array." << endl;
            }
            break;
        }

        case 2:
        {
            int index, newValue;
            cout << "Enter index to update (0-9): ";
            cin >> index;
            if (index < 0 || index >= 10)
            {
                cout << "Invalid index." << endl;
            }
            else
            {
                cout << "Enter new value: ";
                cin >> newValue;
                num[index] = newValue;
                cout << "Element updated." << endl;
            }
            break;
        }

        case 3:
        {
            for (int i = 9; i >= 0; i--)
            {
                rev[9 - i] = num[i];
            }
            cout << "Array reversed." << endl;
            
            cout << "Reversed Array: ";
            for (int i = 0; i < 10; i++)
            {
                cout << rev[i] << " ";
            }
            break;
        }

        case 4:
        {
            cout << "Array: ";
            for (int i = 0; i < 10; i++)
            {
                cout << num[i] << " ";
            }
            cout << endl;
            break;
        }

        case 5:
            cout << "Exiting program." << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}

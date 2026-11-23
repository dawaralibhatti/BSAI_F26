#include <iostream>
using namespace std;
int main()
{
    int num[10], y;
    int count = 0;

    for (int i = 0; i < 10; i++)
    {
        cout << "Enter number at index " << i << ": ";
        cin >> num[i];
    }

    cout << "Array: ";
    for (int i = 0; i < 10; i++)
    {
        cout << num[i] << " ";
    }
    cout << endl;

    cout << "Enter number to search: ";
    cin >> y;
    for (int i = 0; i < 10; i++)
    {
        if (num[i] == y)
        {
            count++;
        }
    }

    if (count == 0)
    {
        cout << y << " does not exist in the array." << endl;
    }
    else
    {
        cout << y << " exists in the array." << endl;
        cout << "It occurs " << count << " time(s)." << endl;
    }
    return 0;
}

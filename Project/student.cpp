// MCQ Test System (Student Menu)
// Rayan Mehboob (83487)

#include <iostream>
using namespace std;

int main() {
    int ch;

do {
  cout << "\n----- STUDENT MENU -----\n";
  cout << "1. Start test\n";
  cout << "2. View my result\n";
  cout << "0. Back to main menu\n";
  cout << "Choice: ";
  cin >> ch;

    if (ch == 1)
        cout << "--- Take test ---\n";
    else if (ch == 2)
        cout << "--- My result ---\n";
    else if (ch == 0)
        cout << "Going back...\n";
    else
        cout << "Invalid choice. Enter 0, 1 or 2.\n";

    } while (ch != 0);

    return 0;
}

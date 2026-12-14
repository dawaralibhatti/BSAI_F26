// MCQ Test System (Teacher Menu)
// Rehan Zeb Khan (82586)

#include <iostream>
using namespace std;

int main(){
    int option;
    do{
    cout << endl;
    cout << "----- TEACHER MENU -----" << endl;
    cout << "1. Add question" << endl;
    cout << "2. Edit question" << endl;
    cout << "3. Delete question" << endl;
    cout << "4. View all questions" << endl;
    cout << "0. Logout" << endl;
    cout << "Choice: ";
    cin >> option;

    switch (option){
        case 1:
            cout << "--- Add question ---" << endl;
            break;
        case 2:
            cout << "--- Edit question ---" << endl;
            break;
        case 3:
            cout << "--- Delete question ---" << endl;
            break;
        case 4:
            cout << "--- Question bank ---" << endl;
            break;
            case 0:
                cout << "Logged out." << endl;
                break;
        default:
                cout << "Invalid choice. Enter 0 to 4." << endl;
        }

    } while (option != 0);

    return 0;
}

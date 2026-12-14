// Student Performance Predictor - Final Version
// Predicts pass/fail risk from marks and recommends the subject to study.
// Concepts used: variables, arrays, loops, if/else, functions, strings.

#include <iostream>
#include <string>
using namespace std;

const int NUM_SUBJECTS = 5;
const string SUBJECTS[NUM_SUBJECTS] = {"Math", "English", "Physics", "Computer", "Islamiat"};

// Keeps asking until the user enters marks between 0 and 100
// (fix for Weakness 1: version 1 accepted any number, even -50 or 900)
double readValidMarks(const string& subject) {
    double m;
    do {
        cout << "Enter marks for " << subject << " (0-100): ";
        cin >> m;
        if (cin.fail()) {          // user typed letters instead of a number
            cin.clear();
            cin.ignore(1000, '\n');
            m = -1;
        }
        if (m < 0 || m > 100)
            cout << "Invalid marks. Try again.\n";
    } while (m < 0 || m > 100);
    return m;
}

// Calculates the average using double
// (fix for Weakness 2: version 1 used integer division and lost decimals)
double calculateAverage(const double marks[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += marks[i];
    return sum / n;
}

// Returns how many subjects are below the passing mark of 40
int countFailedSubjects(const double marks[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (marks[i] < 40)
            count++;
    return count;
}

// Returns the index of the lowest mark
int findWeakestSubject(const double marks[], int n) {
    int weakest = 0;
    for (int i = 1; i < n; i++)
        if (marks[i] < marks[weakest])
            weakest = i;
    return weakest;
}

// Prediction rules (fix for Weakness 3: version 1 ignored failed subjects,
// so a student with 100,100,100,100,0 was predicted "excellent")
string predict(double average, int failed) {
    if (failed >= 2)
        return "High risk of failing";
    else if (failed == 1)
        return "At risk - one subject needs attention";
    else if (average >= 80)
        return "Excellent - very likely to pass";
    else if (average >= 50)
        return "Likely to pass";
    else
        return "Borderline - needs improvement";
}

int main() {
    double marks[NUM_SUBJECTS];
    char again;

    do {   // lets us test many students without restarting
        cout << "\n=== Student Performance Predictor ===\n";
        for (int i = 0; i < NUM_SUBJECTS; i++)
            marks[i] = readValidMarks(SUBJECTS[i]);

        double average = calculateAverage(marks, NUM_SUBJECTS);
        int failed = countFailedSubjects(marks, NUM_SUBJECTS);
        int weakest = findWeakestSubject(marks, NUM_SUBJECTS);

        cout << "\nAverage marks   : " << average << endl;
        cout << "Failed subjects : " << failed << endl;
        cout << "Prediction      : " << predict(average, failed) << endl;
        cout << "Study more      : " << SUBJECTS[weakest]
             << " (" << marks[weakest] << " marks)" << endl;

        cout << "\nCheck another student? (y/n): ";
        cin >> again;
    } while (again == 'y' || again == 'Y');

    return 0;
}
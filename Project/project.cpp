#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX_QUESTIONS = 20;
const int MAX_STUDENTS = 50;
const string TEACHER_PASSWORD = "admin123";

// ---------- Structures ----------
struct Question
{
    string text;
    string options[4];
    char correct;
};

struct Result
{
    string name;
    int roll;
    int score;
    int total;
};

// ---------- Global data ----------
Question questions[MAX_QUESTIONS];
int questionCount = 0;

Result results[MAX_STUDENTS];
int resultCount = 0;

// ---------- Helper functions ----------
int getNumber() 
{
    int n;
    cin >> n;
    return n;
}

char getAnswer() 
{
    char ch;
    do 
    {
        cout << "Your answer (A/B/C/D): ";
        cin >> ch;
        cin.ignore();
        if (ch >= 'a' && ch <= 'd')
            ch = ch - 32;
        if (ch < 'A' || ch > 'D')
            cout << "Invalid choice! Try again.\n";
    } while (ch < 'A' || ch > 'D');
    return ch;
}

void printLine() 
{
    cout << "==========================================\n";
}

void loadSampleQuestions() 
{
    questions[0].text = "Which language is used to write this program?";
    questions[0].options[0] = "Python";
    questions[0].options[1] = "C++";
    questions[0].options[2] = "Java";
    questions[0].options[3] = "HTML";
    questions[0].correct = 'B';

    questions[1].text = "Which header is needed for cout and cin?";
    questions[1].options[0] = "<iostream>";
    questions[1].options[1] = "<iomanip>";
    questions[1].options[2] = "<string>";
    questions[1].options[3] = "<cmath>";
    questions[1].correct = 'A';

    questions[2].text = "Which loop always runs at least once?";
    questions[2].options[0] = "for";
    questions[2].options[1] = "while";
    questions[2].options[2] = "do while";
    questions[2].options[3] = "none of these";
    questions[2].correct = 'C';

    questionCount = 3;
}

// ---------- Teacher section ----------
void addQuestion() 
{
    if (questionCount >= MAX_QUESTIONS) 
    {
        cout << "Question bank is full!\n";
        return;
    }

    Question q;
    cout << "\nEnter question: ";
    getline(cin >> ws, q.text);

    for (int i = 0; i < 4; i++)
    {
        cout << "Option " << char('A' + i) << ": ";
        getline(cin >> ws, q.options[i]);
    }

    char ans;
    do 
    {
        cout << "Correct option (A/B/C/D): ";
        cin >> ans;
        cin.ignore(1000, '\n');
        if (ans >= 'a' && ans <= 'd')
            ans = ans - 32;
    } while (ans < 'A' || ans > 'D');
    q.correct = ans;

    questions[questionCount] = q;
    questionCount++;
    cout << "Question added successfully!\n";
}

void viewQuestions() 
{
    if (questionCount == 0) 
    {
        cout << "\nNo questions available.\n";
        return;
    }

    printLine();
    cout << "           QUESTION BANK\n";
    printLine();
    for (int i = 0; i < questionCount; i++) 
    {
        cout << "Q" << i + 1 << ". " << questions[i].text << endl;
        for (int j = 0; j < 4; j++)
            cout << "   " << char('A' + j) << ") " << questions[i].options[j] << endl;
        cout << "   Correct Answer: " << questions[i].correct << endl << endl;
    }
}

void teacherMenu() 
{
    int choice;
    do {
        cout << "\n-------------- TEACHER MENU --------------\n";
        cout << "1. Add Question\n";
        cout << "2. View All Questions\n";
        cout << "3. Logout\n";
        cout << "Enter choice: ";
        choice = getNumber();

        if (choice == 1)
            addQuestion();
        else if (choice == 2)
            viewQuestions();
        else if (choice == 3)
            cout << "Logged out.\n";
        else
            cout << "Invalid choice!\n";
    } while (choice != 3);
}

void teacherLogin() 
{
    string pass;
    int attempts = 0;

    while (attempts < 3) {
        cout << "\nEnter teacher password: ";
        getline(cin >> ws, pass);

        if (pass == TEACHER_PASSWORD) {
            cout << "Login successful!\n";
            teacherMenu();
            return;
        } else {
            attempts++;
            cout << "Wrong password! Attempts left: " << 3 - attempts << endl;
        }
    }
    cout << "Too many failed attempts. Returning to main menu.\n";
}

// ---------- Student section ----------
void takeTest() 
{
    if (questionCount == 0) 
    {
        cout << "\nNo questions available. Ask the teacher to add some.\n";
        return;
    }
    if (resultCount >= MAX_STUDENTS) 
    {
        cout << "\nMaximum number of students reached!\n";
        return;
    }

    Result r;
    cout << "\nEnter your name: ";
    getline(cin >> ws, r.name);
    cout << "Enter your roll number: ";
    r.roll = getNumber();

    // Check if this roll number already attempted
    for (int i = 0; i < resultCount; i++) {
        if (results[i].roll == r.roll) {
            cout << "This roll number has already taken the test!\n";
            return;
        }
    }

    r.score = 0;
    r.total = questionCount;

    cout << "\n------ TEST STARTED ------\n";
    for (int i = 0; i < questionCount; i++) 
    {
        cout << "\nQ" << i + 1 << ". " << questions[i].text << endl;
        for (int j = 0; j < 4; j++)
            cout << "   " << char('A' + j) << ") " << questions[i].options[j] << endl;

        char ans = getAnswer();
        if (ans == questions[i].correct)
            r.score++;
    }

    results[resultCount] = r;
    resultCount++;

    cout << "\nTest completed! Use 'Check Result' to see your score.\n";
}

void checkResult() 
{
    if (resultCount == 0) {
        cout << "\nNo results available yet.\n";
        return;
    }

    cout << "\nEnter your roll number: ";
    int roll = getNumber();

    bool found = false;
    for (int i = 0; i < resultCount; i++) {
        if (results[i].roll == roll) {
            found = true;
            double percent = (results[i].score * 100.0) / results[i].total;

            printLine();
            cout << "              RESULT CARD\n";
            printLine();
            cout << left << setw(15) << "Name"       << ": " << results[i].name << endl;
            cout << left << setw(15) << "Roll No"    << ": " << results[i].roll << endl;
            cout << left << setw(15) << "Total Marks"<< ": " << results[i].total << endl;
            cout << left << setw(15) << "Obtained"   << ": " << results[i].score << endl;
            cout << left << setw(15) << "Percentage" << ": " << fixed << setprecision(2)
                 << percent << "%" << endl;
            cout << left << setw(15) << "Status"     << ": ";
            if (percent >= 50)
                cout << "PASS\n";
            else
                cout << "FAIL\n";
            printLine();
            break;
        }
    }

    if (!found)
        cout << "No result found for roll number " << roll << endl;
}

// ---------- Main ----------
int main() 
{
    loadSampleQuestions();

    int choice;
    do 
    {
        cout << "\n";
        printLine();
        cout << "               MCQ TEST SYSTEM\n";
        printLine();
        cout << "1. Teacher Login\n";
        cout << "2. Take Test\n";
        cout << "3. Check Result\n";
        cout << "4. Exit\n";
        printLine();
        cout << "Enter your choice: ";
        choice = getNumber();

        if (choice == 1)
            teacherLogin();
        else if (choice == 2)
            takeTest();
        else if (choice == 3)
            checkResult();
        else if (choice == 4)
            cout << "\nThank you for using MCQ Test System. Goodbye!\n";
        else
            cout << "\nInvalid choice! Please select 1-4.\n";
    } while (choice != 4);

    return 0;
}
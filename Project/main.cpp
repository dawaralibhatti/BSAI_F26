// MCQ Test System - Programming Fundamentals Project
// Riphah International University, BS AI, Fall 2026
// Dawar Ali Bhatti (82817), Rehan Zeb Khan (82586), Rayan Mehboob (83487)

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_Q = 100;          // size of question bank
const int MAX_R = 200;          // most results shown
const int TEST_SIZE = 10;       // most questions in one test
const string PASSWORD = "teacher123";

// Question bank: parallel arrays (same index = same question)
string subject[MAX_Q];
string question[MAX_Q];
string options[MAX_Q][4];
char answer[MAX_Q];
int total = 0;

struct Result
{
    string name;
    string subject;
    int score;
    int total;
};

// ================= FUNCTIONS =================

string readLine(string prompt)
{
    string text;
    cout << prompt;
    if (!getline(cin, text))
        exit(0);                // input closed
    return text;
}

string readText(string prompt)
{
    string text = readLine(prompt);
    for (int i = 0; i < (int)text.length(); i++)
        if (text[i] == '|')
            text[i] = '/';
    return text;
}

string readRequired(string prompt)
{
    string text;
    do
    {
        text = readText(prompt);
    } while (text.find_first_not_of(" \t") == string::npos);
    return text;
}

int readNumber(string prompt, int low, int high)
{
    while (true)
    {
        string text = readLine(prompt);
        int n = atoi(text.c_str());
        bool digits = text.length() > 0 && text.length() < 6 &&
                      text.find_first_not_of("0123456789") == string::npos;
        if (digits && n >= low && n <= high)
            return n;
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

// converts A, B, C, D to small letters; returns 0 if invalid
char toOption(string text)
{
    if (text.length() != 1)
        return 0;
    char c = text[0];
    if (c >= 'A' && c <= 'D')
        c = c - 'A' + 'a';
    return (c >= 'a' && c <= 'd') ? c : 0;
}

char readOption(string prompt)
{
    char c;
    while ((c = toOption(readLine(prompt))) == 0)
        cout << "Please enter a, b, c or d.\n";
    return c;
}

// cuts one field (up to '|') from the front of a line
string nextField(string &line)
{
    size_t pos = line.find('|');
    string field = line.substr(0, pos);
    line = (pos == string::npos) ? "" : line.substr(pos + 1);
    return field;
}

void showOptions(int i)
{
    cout << "  a) " << options[i][0] << "\tb) " << options[i][1] << "\n";
    cout << "  c) " << options[i][2] << "\td) " << options[i][3] << "\n";
}

// ================= MENU AND FILES (Dawar) =================

void loadQuestions()
{
    ifstream file("questions.txt");
    string line;
    total = 0;
    while (total < MAX_Q && getline(file, line))
    {
        // remove the Windows line ending if present
        if (line.length() > 0 && line[line.length() - 1] == '\r')
            line.erase(line.length() - 1);

        subject[total] = nextField(line);
        question[total] = nextField(line);
        for (int j = 0; j < 4; j++)
            options[total][j] = nextField(line);
        answer[total] = toOption(nextField(line));

        if (answer[total] != 0)     // skip blank or broken lines
            total++;
    }
    file.close();
}

void saveQuestions()
{
    ofstream file("questions.txt");
    if (!file)
    {
        cout << "Error: could not save questions.txt\n";
        return;
    }
    for (int i = 0; i < total; i++)
    {
        file << subject[i] << '|' << question[i] << '|';
        for (int j = 0; j < 4; j++)
            file << options[i][j] << '|';
        file << answer[i] << '\n';
    }
    file.close();
}

// ================= TEACHER MODULE (Rehan) =================

bool teacherLogin()
{
    for (int tries = 3; tries > 0; tries--)
    {
        if (readLine("Password: ") == PASSWORD)
            return true;
        cout << "Wrong password. Attempts left: " << tries - 1 << "\n";
    }
    return false;
}

void viewQuestions()
{
    if (total == 0)
    {
        cout << "No questions yet.\n";
        return;
    }
    for (int i = 0; i < total; i++)
    {
        cout << "\n" << i + 1 << ". [" << subject[i] << "] " << question[i] << "\n";
        showOptions(i);
        cout << "  Answer: " << answer[i] << "\n";
    }
}

void addQuestion()
{
    if (total >= MAX_Q)
    {
        cout << "Question bank is full.\n";
        return;
    }
    subject[total] = readRequired("Subject: ");
    question[total] = readRequired("Question: ");
    for (int j = 0; j < 4; j++)
    {
        string label = "Option ";
        label += char('a' + j);
        options[total][j] = readRequired(label + ": ");
    }
    answer[total] = readOption("Correct option (a-d): ");
    total++;
    saveQuestions();
    cout << "Question added.\n";
}

// keeps the old value if the teacher just presses Enter
void change(string label, string &value)
{
    string text = readText(label + " [" + value + "]: ");
    if (text != "")
        value = text;
}

void editQuestion()
{
    viewQuestions();
    if (total == 0)
        return;
    int n = readNumber("\nQuestion number to edit (0 = cancel): ", 0, total);
    if (n == 0)
        return;
    int i = n - 1;

    cout << "Press Enter to keep the old value.\n";
    change("Subject", subject[i]);
    change("Question", question[i]);
    for (int j = 0; j < 4; j++)
    {
        string label = "Option ";
        label += char('a' + j);
        change(label, options[i][j]);
    }
    string prompt = "Correct option [";
    prompt += answer[i];
    prompt += "]: ";
    char c = toOption(readLine(prompt));
    if (c != 0)
        answer[i] = c;

    saveQuestions();
    cout << "Question updated.\n";
}

void deleteQuestion()
{
    viewQuestions();
    if (total == 0)
        return;
    int n = readNumber("\nQuestion number to delete (0 = cancel): ", 0, total);
    if (n == 0 || readLine("Are you sure? (y/n): ") != "y")
        return;

    // shift the later questions one place back
    for (int i = n - 1; i < total - 1; i++)
    {
        subject[i] = subject[i + 1];
        question[i] = question[i + 1];
        for (int j = 0; j < 4; j++)
            options[i][j] = options[i + 1][j];
        answer[i] = answer[i + 1];
    }
    total--;
    saveQuestions();
    cout << "Question deleted.\n";
}

void teacherMenu()
{
    if (!teacherLogin())
        return;
    int choice;
    do
    {
        cout << "\n----- TEACHER MENU -----\n"
             << "1. Add question\n2. Edit question\n3. Delete question\n"
             << "4. View questions\n0. Back\n";
        choice = readNumber("Choice: ", 0, 4);
        switch (choice)
        {
            case 1: addQuestion(); break;
            case 2: editQuestion(); break;
            case 3: deleteQuestion(); break;
            case 4: viewQuestions(); break;
        }
    } while (choice != 0);
}

// ================= STUDENT AND RESULTS (Rayan) =================

void saveResult(const Result &r)
{
    ofstream file("results.txt", ios::app);   // append, keep old results
    if (!file)
    {
        cout << "Error: could not save result.\n";
        return;
    }
    file << r.name << '|' << r.subject << '|' << r.score << '|' << r.total << '\n';
    file.close();
    cout << "Saved to results.txt\n";
}

void takeTest()
{
    if (total == 0)
    {
        cout << "No questions yet. Ask your teacher to add some.\n";
        return;
    }

    // make a list of subjects without repeats
    string list[MAX_Q];
    int count = 0;
    for (int i = 0; i < total; i++)
    {
        bool found = false;
        for (int k = 0; k < count; k++)
            if (list[k] == subject[i])
            {
                found = true;
                break;
            }
        if (!found)
            list[count++] = subject[i];
    }

    Result r;
    r.name = readRequired("Your name: ");
    cout << "\nSubjects:\n";
    for (int k = 0; k < count; k++)
        cout << k + 1 << ". " << list[k] << "\n";
    r.subject = list[readNumber("Choose subject: ", 1, count) - 1];

    // collect the positions of this subject's questions
    int picked[MAX_Q];
    int n = 0;
    for (int i = 0; i < total; i++)
        if (subject[i] == r.subject)
            picked[n++] = i;

    // shuffle so every test has a different order
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int temp = picked[i];
        picked[i] = picked[j];
        picked[j] = temp;
    }

    r.total = (n < TEST_SIZE) ? n : TEST_SIZE;
    r.score = 0;

    for (int q = 0; q < r.total; q++)
    {
        int i = picked[q];
        cout << "\nQ" << q + 1 << "/" << r.total << "  " << question[i] << "\n";
        showOptions(i);
        if (readOption("Answer: ") == answer[i])
        {
            cout << "Correct!\n";
            r.score++;
        }
        else
            cout << "Wrong. Correct answer: " << answer[i] << "\n";
    }

    cout << "------------------------------\n";
    cout << "Score: " << r.score << "/" << r.total
         << " (" << r.score * 100 / r.total << "%)\n";
    saveResult(r);
}

void viewResults()
{
    ifstream file("results.txt");
    Result list[MAX_R];
    int count = 0;
    string line;
    while (getline(file, line))
    {
        Result r;
        r.name = nextField(line);
        r.subject = nextField(line);
        r.score = atoi(nextField(line).c_str());
        r.total = atoi(nextField(line).c_str());
        if (r.total <= 0)
            continue;               // skip broken lines
        if (count == MAX_R)         // full: drop the oldest result
        {
            for (int i = 0; i < MAX_R - 1; i++)
                list[i] = list[i + 1];
            count--;
        }
        list[count++] = r;
    }
    file.close();

    if (count == 0)
    {
        cout << "No results yet.\n";
        return;
    }

    // bubble sort: highest percentage first
    for (int pass = 0; pass < count - 1; pass++)
        for (int i = 0; i < count - 1 - pass; i++)
            if (list[i].score * 100 / list[i].total <
                list[i + 1].score * 100 / list[i + 1].total)
            {
                Result temp = list[i];
                list[i] = list[i + 1];
                list[i + 1] = temp;
            }

    cout << "\nName\t\tSubject\t\tScore\tPercent\n";
    cout << "----------------------------------------------\n";
    for (int i = 0; i < count; i++)
    {
        cout << list[i].name << (list[i].name.length() < 8 ? "\t\t" : "\t")
             << list[i].subject << (list[i].subject.length() < 8 ? "\t\t" : "\t")
             << list[i].score << "/" << list[i].total << "\t"
             << list[i].score * 100 / list[i].total << "%\n";
    }
}

int main()
{
    srand(time(0));
    loadQuestions();

    int choice;
    do
    {
        cout << "\n===== MCQ TEST SYSTEM =====\n"
             << "1. Teacher login\n2. Student: take test\n"
             << "3. View results\n0. Exit\n";
        choice = readNumber("Choice: ", 0, 3);
        switch (choice)
        {
            case 1: teacherMenu(); break;
            case 2: takeTest(); break;
            case 3: viewResults(); break;
            case 0: cout << "Goodbye!\n"; break;
        }
    } while (choice != 0);

    return 0;
}

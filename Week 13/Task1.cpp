#include<iostream>
using namespace std;

void add(int a, int b);
void subtract(int a, int b);
void multiply(int a, int b);
void divide(int a, int b);
void power(int a, int b);

int main()
{
    int a,b;
    cout<<"Enter a number: ";
    cin>>a;
    cout<<"Enter another number: ";
    cin>>b;

    cout<<"\n1 for addition \n2 for subtraction \n3 for multiplication \n4 for division \n5 for power\nEnter your choice: ";
    int choice;
    cin>>choice;
    switch(choice)
    {
        case 1: 
            add(a, b);
            break;
        case 2:
            subtract(a, b);
            break;
        case 3:
            multiply(a, b);
            break;
        case 4:
            divide(a, b);
            break;
        case 5:
            power(a, b);
            break;
        default:
            cout << "Invalid choice!" << endl;
    }
    return 0;
}

void add(int a, int b)
{
    int c = a + b;
    cout << "\nSum: " << c << endl;
    cout<<endl<<"Dawar Ke Programs"<<endl;
}

void subtract(int a, int b)
{
    int c = a - b;
    cout << "\nDifference: " << c << endl;
    cout<<endl<<"Dawar Ke Programs"<<endl;
}

void multiply(int a, int b)
{
    int c = a * b;
    cout << "\nProduct: " << c << endl;
    cout<<endl<<"Dawar Ke Programs"<<endl;
}

void divide(int a, int b)
{
    if(b != 0)
    {
        int c = a / b;
        cout << "\nQuotient: " << c << endl;
        cout<<endl<<"Dawar Ke Programs"<<endl;
    }
    else
    {
        cout << "Error: Division by zero!" << endl;
        cout<<endl<<"Dawar Ke Programs"<<endl;
    }
}

void power(int a, int b)
{
    int c = 1;
    for(int i = 0; i < b; i++)
    {
        c *= a;
    }
    cout << "\nPower: " << c << endl;
    cout<<endl<<"Dawar Ke Programs"<<endl;
}
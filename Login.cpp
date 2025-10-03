#include <iostream>
#include <string>
#include <fstream>

using namespace std;

bool newUser(int);
bool userLogin(int);

int main() {
	double userInput;
    bool loggedIn = false;

    do {
        cout << "~*~*~*~*~*~*Wecome to the Login Function~*~*~*~*~*~*";
        cout << "\n\nWould you like to:\n\n1) Login to your account\n\n2) Create an account\n";
        cout << "\n~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*\n\n";

        do {
            cout << "Please make a selection (1 or 2): ";
            cin >> userInput; //get user choice selection
        } while (userInput != 1 && userInput != 2);

        if (userInput == 1) { //determines the user selection
            loggedIn = userLogin(0);
        }
        else {
            loggedIn = newUser(0); //calls the create user process
        }
    } while (!loggedIn);
}



bool newUser(int) {
    string email;
    cout << "\nPlease enter your email: ";
    cin >> email;

    ifstream inputFile("email-database.txt"); //opens email database to check if email already exists
    if (!inputFile.is_open()) {
        cout << "\nCreating email-database.txt...\n"; //creates email database if it doesn't exists on computer
        ofstream temp("email-database.txt"); 
        temp.close();
        inputFile.open("email-database.txt");
    }

    string line;
    bool emailExists = false;

    while (getline(inputFile, line)) { //checks through lines in database to see if email exists
        if (line == email) {
            cout << "\n*This email is already in use*";
            emailExists = true;
            break;
        }
    }

    inputFile.close(); //closes email database

    if (emailExists) { //ends function as false if email already exists
        cout << endl << endl;
        return false;
    }

    string password;
    cout << "\nPlease enter your password: ";
    cin >> password;

    ofstream outputFile("email-database.txt", ios::app); //opens email database to write the user email
    if (!outputFile.is_open()) {
        cout << "\nError opening email file";
        return false;
    }

    outputFile << email << endl; //writes email
    outputFile.close(); //closes email database

    ofstream outputFile2("password-database.txt", ios::app); //opens  password database to write user password
    if (!outputFile2.is_open()) {
        cout << "\nCreating password-database.txt...\n"; //creates password database if it doesn't exists on computer
        ofstream temp("password-database.txt");
        temp.close();
        outputFile2.open("password-database.txt");
    }

    outputFile2 << password << endl; //writes password
    outputFile2.close(); //closes password database

    cout << endl << "Accout created successfully.\nPlease login to your account now.\n\n";

    return false; //ends function as false to repeat do-while loop
}



bool userLogin(int) {
    string email, password;
    cout << "\nPlease enter your email: ";
    cin >> email;
    cout << "\nPlease enter your password: ";
    cin >> password;

    ifstream emailFile("email-database.txt"); //opens both email and password databases
    ifstream passFile("password-database.txt");

    if (!emailFile.is_open() || !passFile.is_open()) { //ensures both files are open
        cout << "\nError 404 - Could not open one or more database files.";
        return false;
    }

    string emailLine, passLine;
    int lineNumber = 0;
    bool loginSuccess = false;

    while (getline(emailFile, emailLine) && getline(passFile, passLine)) { //checks the lines of both databases
        if (emailLine == email) {
            if (passLine == password) { // checks if password matches the email line
                loginSuccess = true;
                break;
            }
            else {
                cout << "\nIncorrect password.\n\n";
                return false;
            }
        }
        lineNumber++; //increments line number to ensure lines match
    }

    if (!loginSuccess) {
        cout << "\nEmail not found.\nPlease create an account\n\n";
        return false;
    }
    else {
        cout << "\nLogin successful. Welcome back!\nTransfering user to dashboard...\n\n";
        return true;
    }
}
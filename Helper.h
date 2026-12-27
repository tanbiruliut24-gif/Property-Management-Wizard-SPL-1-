#pragma once

#include<iostream>
#include<cstdlib>
#include<string>
#include<vector>
using namespace std;

//adding a new service or a new area

const vector<string> CATEGORIES = {
    "Electrician","Plumber","AC Repair","Carpenter","Painter","Cleaner"
};

const vector<string> AREAS = {
    "Gazipur", "Tongi", "Uttara", "Mirpur", "Dhanmondi"
};


//Printing
void printLine(){
    cout << "------------------------------------------------------------------------" << endl;
}

void printTitle(string title){
    cout << endl;
    printLine();
    cout << "  " << title << endl;
    printLine();
}

//Taking input:

//Shows a message and reads one full line typed by the user.
string readLine(string message){
    string text;
    cout << message;
    getline(cin, text);

    // If the input is closed (Ctrl+Z on Windows, Ctrl+D on Linux), stop the program.
    // Without this check the program would keep asking forever.
    if (cin.eof()){
        cout << endl << "Input closed. Program stopped." << endl;
        exit(0);
    }
    return text;
}

//Reads a line that is not empty.
//The | sign is not allowed, because we use | to separate data in our files.
string readText(string message){
    while (true){
        string text = readLine(message);

        for(int i = 0; i < (int)text.length(); i++){
            if(text[i] == '|'){
                text[i] = ' ';
            }
        }

        if(text.length() > 0){
            return text;
        }
        cout << "This cannot be empty. Try again." << endl;
    }
}

// Returns true if every character of the text is a digit (0 to 9).
bool isAllDigits(string text){
    if (text.length() == 0) {
        return false;
    }
    for (int i = 0; i < (int)text.length(); i++){
        if (text[i] < '0' || text[i] > '9'){
            return false;
        }
    }
    return true;
}

// Reads a number between low and high. Keeps asking until the input is correct.
int readNumber(string message,int low,int high){
    while(true){
        string text = readLine(message);

        if(isAllDigits(text) && text.length() <= 6){
            int number = stoi(text);          // stoi changes "25" (text) into 25 (number)
            if(number >= low && number <= high){
                return number;
            }
        }
        cout << "Please enter a number from " << low << " to " << high << "." << endl;
    }
}

// Shows a numbered list and returns the item that the user chooses.
string chooseFromList(string title, vector<string> items){
    cout << title << endl;
    for (int i = 0; i < (int)items.size(); i++) {
        cout << "  " << i + 1 << ". " << items[i] << endl;
    }
    int choice = readNumber("> ", 1, items.size());
    return items[choice - 1];
}

//Checking:

// A phone number must have 11 digits and start with 01.
bool isValidPhone(string phone){
    if (phone.length() != 11) {
        return false;
    }
    if (!isAllDigits(phone)){
        return false;
    }
    if (phone[0] != '0' || phone[1] != '1'){
        return false;
    }
    return true;
}

//A PIN must have exactly 4 digits.
bool isValidPin(string pin){
    return pin.length() == 4 && isAllDigits(pin);
}



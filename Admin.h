#pragma once
#include<iomanip>
#include "User.h"


class Admin:public User{                      
public:
    Admin(int userId,string userName,string userPhone,string userArea)
        : User(userId, userName, userPhone, userArea) {
    }


    void showMenu(Storage& db){                  //Show admin menu and handle user choice
        while(true) {
            printTitle("Admin Menu - " + name);
            cout<< " 1. View All Users" << endl;
            cout << " 2. Change PIN" << endl;
            cout<< " 0. Logout" << endl;
            int choice = readNumber("> ", 0, 2);

            if(choice == 1){
                viewAllUsers(db);
            } else if(choice == 2){
                changePin(db);
            } else{
                cout << "Logged out." << endl;
                return;
            } 
        } 
        }
            


private:
    void viewAllUsers(Storage& db){
        printTitle("All Users");
        cout<<left << setw(5) << "ID" << setw(22) << "Name" << setw(13) << "Phone"
             << setw(12) << "Role" << "Area" << endl;
        printLine();

        for(int i = 0; i < (int)db.users.size(); i++){
            cout<< left << setw(5) << db.users[i].id << setw(22) << db.users[i].name
                 << setw(13) << db.users[i].phone << setw(12) << db.users[i].role
                 << db.users[i].area << endl;
        }  }
    
    };

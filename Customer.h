#pragma once
#include <iomanip>
#include "User.h"
public:
    Customer(int userId, string userName, string userPhone, string userArea)
        : User(userId, userName, userPhone, userArea){
        }
        void showMenu(Storage& db){
            while(true){
                printTitle("Customer Menu - " + name);
                cout<<" 1. Find a Service" << endl;
                cout<<" 2. My Profile"<<endl;
                cout<<" 3. Edit My Address"<<endl;
                cout<<" 4. Change PIN"<< endl;
                cout<<" 0. Logout"<<endl;
                int choice=readNumber("> ", 0, 4);
            }
        }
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
            cout<<  " 1. View All Users" << endl;
            cout << "2. Verify a Contractor" << endl;
            cout << "3. Summary" << endl;
            cout << "4. Change PIN" << endl;
            cout<< "0. Logout" << endl;
            int choice = readNumber("> ", 0,4);

            if(choice == 1){
                viewAllUsers(db);
            } else if(choice == 2){
                verifyContractor(db);
            } else if(choice == 3){
                showSummary(db);
            } else if(choice == 4){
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
    


                                                    
    //showing not verified contractor
    void verifyContractor(Storage& db){           
        printTitle("Verify a Contractor");

        vector<int> list;
        for(int i = 0; i < (int)db.contractors.size(); i++) {
            if (db.contractors[i].verified == false) {
                list.push_back(i);
            }
        }

        if(list.size() == 0) {
            cout<< "All contractors are already verified." << endl;
            return;
        }

        for(int i = 0; i < (int)list.size(); i++) {
            ContractorRecord c = db.contractors[list[i]];
            UserRecord u = db.users[db.findUserById(c.userId)];
            cout << " " << i + 1 << ". " << u.name << " - " << c.category << ", " << u.area
                 << ", " << c.experience << " years, " << u.phone << endl;
        }

        int pick = readNumber("Select contractor to verify (0 = back): ", 0, list.size());
        if (pick == 0) {
            return;
        }

        db.contractors[list[pick - 1]].verified = true;
        db.save();
        cout << "Contractor verified." << endl;
       }
       // counts users of each kind
    void showSummary(Storage& db) {
        printTitle("Summary");

        int customers = 0;
        for (int i = 0; i < (int)db.users.size(); i++) {
            if (db.users[i].role == "customer") {
                customers++;
            }
        }

        int verified = 0;
        for (int i = 0; i < (int)db.contractors.size(); i++) {
            if (db.contractors[i].verified) {
                verified++;
            }
        }

        cout << "Total users          : " << db.users.size() << endl;
        cout << "Customers            : " << customers << endl;
        cout << "Contractors          : " << db.contractors.size() << endl;
        cout << "Verified contractors : " << verified << endl;
    }


};

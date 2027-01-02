#pragma once
#include <iomanip>
#include "User.h"
class Customer : public User{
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

                if(choice==1){
                    findService(db);
                }
                else if(choice==2){
                    printTitle("My Profile");
                    showProfile();
                    int position=db.findUserById(id);
                    cout<< "Address: " << db.users[position].address << endl;
                }
                else if(choice ==3){
                    editAddress(db);
                }
                else if(choice==4){
                    changePin(db);
                }
                else{
                    cout<< "Logged out."<<endl;
                    return;
                }
            }
        }

        private:
            void findService(Storage& db){
                printTitle("Find a Service");
                string category=chooseFromList("Which service do you need?", CATEGORIES);
            vector<int> list;
            for(int i=0;i<(int)db.contractors.size();i++){
                int u=db.findUserById(db.contractors[i].userId);
                if(db.contractors[i].category == category && db.users[u].area == area){
                    list.push_back(i);
                }
            }

            if(list.size()==0){
                cout<< "Sorry, no "<< category << " found in " << area << "." << endl;
                return;
            }

            for(int i=0;i<(int)list.size();i++){
                for(int j=0;j+1<(int)list.size();j++){
                    if(db.contractors[list[j]].price>db.contractors[list[j+1]].price){
                        int temp=list[j];
                        list[j]=list[j+1];
                        list[j+1]=temp;
                    }
                }
            }
            cout<<endl<<category<<" in "<<area<<" (lowest price first):"<< endl;
            cout<<left<<setw(4)<<"No"<<setw(22)<< "Name"<<setw(10)<<"Price"
                <<setw(12)<<"Experience"<<setw(13)<<"Phone"<<"Verified"<<endl;
            printLine();

            for(int i=0;i<(int)list.size();i++){
                ContractorRecord c = db.contractors[list[i]];
                UserRecord u = db.users[db.findUserById(c.userId)];
                string verifiedText = "No";
                if(c.verified){
                    verifiedText="Yes";
                }
                cout<<left<<setw(4)<<i+1<<setw(22)<<u.name
                <<setw(10)<<to_string(c.price)+" tk"
                <<setw(12)<<to_string(c.experience)+ " yr"
                <<setw(13)<< u.phone << verifiedText << endl;
                }
            }

            void editAddress(Storage& db){
                printTitle("Edit My Address");
                int position = db.findUserById(id);
                cout<<"Current address: "<< db.users[position].address<<endl;

                db.users[position].address = readText("New address (house / road): ");
                db.save();
                //
                cout << "Address updated." << endl;
            }
        };
        

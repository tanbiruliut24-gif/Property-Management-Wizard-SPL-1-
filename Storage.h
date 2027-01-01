#pragma once
#include <fstream>
#include "Helper.h"


struct UserRecord {
    int id;
    string name;
    string phone;
    string pin;
    string role;      // customer, contractor or admin
    string area;
    string address;
};

struct ContractorRecord {
    int userId;
    string category;
    int price;
    int experience;
    bool verified;
};

class Storage {
public:
    vector<UserRecord> users;
    vector<ContractorRecord> contractors;

    Storage() {
    
    };

    // find functions return the index, or -1 if not found
    int findUserById(int userId) {
        for (int i = 0; i < (int)users.size(); i++) {
            if (users[i].id == userId) {
                return i;
            }
        }
        return -1;
    }
     int findContractor(int userId) {
        for (int i = 0; i < (int)contractors.size(); i++) {
            if (contractors[i].userId == userId) {
                return i;
            }
        }
        return -1;
    }

    int nextUserId() {
        if (users.size() == 0) {
            return 1;
        }
        return users[users.size() - 1].id + 1;
    }
     int addUser(string name, string phone, string pin, string role, string area, string address) {
        UserRecord u;
        u.id = nextUserId();
        u.name = name;
        u.phone = phone;
        u.pin = pin;
        u.role = role;
        u.area = area;
        u.address = address;
        users.push_back(u);
        return u.id;
    }
    int addContractor(string name, string phone, string pin, string area, string address,
                      string category, int price, int experience, bool verified) {
        int userId = addUser(name, phone, pin, "contractor", area, address);
        ContractorRecord c;
        c.userId = userId;
        c.category = category;
        c.price = price;
        c.experience = experience;
        c.verified = verified;
        contractors.push_back(c);
        return userId;
    }
    void save() {
        ofstream userFile("users.txt");
        for (int i = 0; i < (int)users.size(); i++) {
            userFile << users[i].id << "|" << users[i].name << "|" << users[i].phone << "|"
                     << users[i].pin << "|" << users[i].role << "|" << users[i].area << "|"
                     << users[i].address << endl;
        }
        userFile.close();

        ofstream contractorFile("contractors.txt");
        for (int i = 0; i < (int)contractors.size(); i++) {
            contractorFile << contractors[i].userId << "|" << contractors[i].category << "|"
                           << contractors[i].price << "|" << contractors[i].experience << "|"
                           << contractors[i].verified << endl;
        }
        contractorFile.close();
    }
};

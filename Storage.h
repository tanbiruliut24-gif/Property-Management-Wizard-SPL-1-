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
        load();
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
        save();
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
        save();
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
    void load() {
        users.clear();
        contractors.clear();
        string line;

        ifstream userFile("users.txt");
        while (getline(userFile, line)) {
            vector<string> parts = splitLine(line);
            if (parts.size() == 7) {
                UserRecord u;
                u.id = stoi(parts[0]);
                u.name = parts[1];
                u.phone = parts[2];
                u.pin = parts[3];
                u.role = parts[4];
                u.area = parts[5];
                u.address = parts[6];
                users.push_back(u);
            }
        }
        userFile.close();
    }
};

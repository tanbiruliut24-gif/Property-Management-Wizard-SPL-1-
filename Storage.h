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

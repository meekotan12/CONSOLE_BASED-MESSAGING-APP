#include <iostream>
#include "user.h"
#include <fstream>
#include "validation.h"
#include <algorithm>
using namespace std;

std::string user::userToFile() {
    return name + "|" + username + "|" + password + "|" + secQ + "|" + secA + "|" + description + "|" + connsToString() + "|" + boolToString(changePassRequest) + "|" + boolToString(changePassApproval) + "|" + boolToString(isLocked) + "|";
}

std::string user::printUser() {
    return name + username + password + secQ + secA;
}

std::string user::connsToString() {
    string conns;
    for (int i = 0; i < connections.size(); i++) {
        conns += connections[i] + ',';
    }
    return conns;
}

void user::addConnections(const string str) {
        connections.push_back(str);
}

string user::getPassword() {
    return password;
}

void user::setDescription(string desc) {
    description = desc;
}

string user::getDescription() {
    return description;
}


void user::setPassword(string p) {
    password = p;
}

string user::getSecQ() {
    return secQ;
}

string user::getSecA() {
    return secA;
}

void user::setChangePassRequest(bool req) {
    changePassRequest = req;
}

bool user::getChangePassRequest() {
    return changePassRequest;
}

void user::setChangePassApproval(bool app) {
    changePassApproval = app;
}

bool user::getChangePassApproval() {
    return changePassApproval;
}

string user::getName() {
    return name;
}

string user::getUsername() {
    return username;
}

vector<string> &user::getConnections() {
    return connections;
}

void user::setName(std::string n) {
    name = n;
}

void user::setSecA(std::string ans) {
    secA = ans;
}

void user::setIsLocked(bool lock) {
    isLocked = lock;
}

bool user::getIsLocked() {
    return isLocked;
}

void user::setUsername(std::string u) {
    username = u;
}




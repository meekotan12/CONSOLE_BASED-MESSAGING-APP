#include <iostream>
using namespace std;

bool isValidName(const std::string& str) {
    if (str.empty()) return false;


    bool hasLetter = false;

    for (char c : str) {
        if (!isalpha(c) && c != ' ') return false;
        if (isalpha(c)) hasLetter = true;
    }

    return hasLetter;
}

bool is8Characters(string str) {
    if (str.length()<8) {
        return false;
    }
    return true;
}


bool isValidNoSpacesNoPipe(const std::string& str) {
    if (str.empty()||!is8Characters(str)) return false;
    for (char c : str) {
        if (c == ' ' || c == '|') {
            return false;
        }
    }
    return true;
}


bool isValidNoPipe(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (c == '|') return false;
    }
    return true;
}

string boolToString(bool b) {
    if (b==true) {
        return "true";
    }
    else {
        return "false";
    }
}

bool stringToBool(string s) {
    if (s=="true") {
        return true;
    }
    else if (s=="false") {
        return false;
    }
}



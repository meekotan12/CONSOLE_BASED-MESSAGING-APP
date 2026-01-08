

#ifndef TEMPOPROJ_VALIDATION_H
#define TEMPOPROJ_VALIDATION_H

#include <unordered_map>
#include "user.h"
bool isValidName(const std::string& str);

bool is8Characters(std::string str);

// Helper function to check if string has no spaces and no '|'
bool isValidNoSpacesNoPipe(const std::string& str);

// Helper function to check if string has no '|'
bool isValidNoPipe(const std::string& str);

bool userExists(std::unordered_map<std::string,user> &m, std::string un);

std::string boolToString(bool b);

bool stringToBool(std::string s);



#endif //TEMPOPROJ_VALIDATION_H
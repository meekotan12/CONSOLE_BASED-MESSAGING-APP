
#ifndef TEMPOPROJ_ADMINMODULE_H
#define TEMPOPROJ_ADMINMODULE_H

#include <unordered_map>
#include <vector>
#include "user.h"
#include "message.h"
#include "loginPage.h"

std::vector<message> adminLoadMessages();

void runAdminModule(std::unordered_map<std::string,user> &users);

void adminViewUsers(std::unordered_map<std::string,user> &users, std::vector<message> &messages);

void adminModifyUser(std::unordered_map<std::string,user> &users, user &target, std::vector<message> &messages);

void changeAdminPassword();

void showUserModule(std::unordered_map<std::string,user> &users, std::vector<message> &messages);

void adminDeleteUser(std::unordered_map<std::string,user> &users, const std::string &u);

void adminPasswordChangeRequests(std::unordered_map<std::string,user> &users);

std::string cipherPassword(const std::string &pass);

void adminViewMessages(std::unordered_map<std::string, user> &users, std::vector<message> &messages);






#endif //TEMPOPROJ_ADMINMODULE_H
#ifndef TEMPOPROJ_LOGINPAGE_H
#define TEMPOPROJ_LOGINPAGE_H

#include <unordered_map>
#include <string>
#include "user.h"

class loginPage{
public:
    static void loginRun();

private:
    static std::unordered_map<std::string, user> users;

    void loadUsers();

    int randomNumberGen();

    std::string oneQuestion();

    void signUp();

    user &logIn();

    bool userExists(std::string un);

    static void saveUsers();
    static void forgotPassword();
    static void changePassword(user& currentUser, const std::string& id);
    static bool adminLogin();
};



#endif
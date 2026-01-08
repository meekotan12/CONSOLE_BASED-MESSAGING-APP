#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <random>
#include "loginPage.h"
#include "validation.h"
#include "messagingModule.h"
#include "adminModule.h"

using namespace std;


unordered_map<string, user> loginPage::users;

void loginPage::loadUsers() {
    string line, key, checkName, checkUsername, checkPassword, checkSecQ, checkSecA, desc, conns, req, app, lock;
    ifstream userFile("users.txt");

    while (getline(userFile, line)) {
        stringstream ss(line);

        getline(ss, key, '|');
        getline(ss, checkName, '|');
        getline(ss, checkUsername, '|');
        getline(ss, checkPassword, '|');
        getline(ss, checkSecQ, '|');
        getline(ss, checkSecA, '|');
        getline(ss, desc, '|');
        getline(ss, conns, '|');
        getline(ss, req, '|');
        getline(ss, app, '|');
        getline(ss, lock, '|');

        user tempUser(checkName, checkUsername, checkPassword, checkSecQ, checkSecA, stringToBool(req), stringToBool(app));
        tempUser.setDescription(desc);
        tempUser.setIsLocked(stringToBool(lock));

        stringstream cs(conns);
        string c;
        while (getline(cs, c, ',')) {
            if (!c.empty()) tempUser.addConnections(c);
        }

        users.insert({key, tempUser});
    }
}

void loginPage::saveUsers() {
    ofstream userFile("users.txt", ios::out);
    if (userFile.is_open()) {
        for (auto it : users) {
            userFile << it.first << '|' << it.second.userToFile() << endl;
        }
    }
    userFile.close();
}

int loginPage::randomNumberGen() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> distribution(0, 9);
    return distribution(gen);
}

string loginPage::oneQuestion() {
    vector<string> question;
    string line;
    ifstream qFile("questions.txt");
    if (qFile.is_open()) {
        while (getline(qFile, line)) question.push_back(line);
    }
    return question[randomNumberGen()];
}

void loginPage::changePassword(user &currentUser, const std::string &id) {
    std::string newPassword, confirmPassword;

    if (id == "forgot") {
        do {
            std::cout << "Enter new Password (no spaces, no '|', and should be 8 characters or more): ";
            std::getline(std::cin, newPassword);

            if (!isValidNoSpacesNoPipe(newPassword) || !is8Characters(newPassword)) {
                std::cout << "Invalid password.\n";
            }
        } while (!isValidNoSpacesNoPipe(newPassword) || !is8Characters(newPassword));

        do {
            std::cout << "Confirm new Password: ";
            std::getline(std::cin, confirmPassword);

            if (confirmPassword != newPassword) {
                std::cout << "Passwords do not match.\n";
            }
        } while (confirmPassword != newPassword);

        currentUser.setPassword(newPassword);
        std::cout << "Password successfully changed.\n";

        saveUsers();
    }
}


void loginPage::forgotPassword() {
    std::string answer, un;
    char choice;

    std::cout << "Enter your username: ";
    std::getline(std::cin, un);


    auto it = users.find(un);
    if (it == users.end()) {
        std::cout << "Username not found.\n";
        return;
    }

    user &currentUser = it->second;

    if (currentUser.getChangePassApproval()) {
        std::cout << "Your request has been approved. You may now change your password.\n";
        changePassword(currentUser, "forgot");
        return;
    }


    if (currentUser.getChangePassRequest()) {
        std::cout << "You have already requested a password reset. Please wait for admin approval.\n";
        return;
    }


    while (true) {
        std::cout << "Security Question: " << currentUser.getSecQ() << "\n";
        std::cout << "Answer: ";
        std::getline(std::cin, answer);

        if (answer == currentUser.getSecA()) {
            currentUser.setChangePassRequest(true);
            std::cout << "Password reset request successful! Please wait for admin approval.\n";
            saveUsers();
            return;
        }

        std::cout << "Incorrect answer.\n";
        std::cout << "1. Try again\n";
        std::cout << "0. Return to main login menu\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == '0') {
            std::cout << "Returning to main login menu...\n";
            return;
        }

        if (choice != '1') {
            std::cout << "Invalid choice.\n";
        }
    }
}

bool loginPage::userExists(string un) {
    auto it = users.find(un);
        if (it == users.end()) {
            return false;
        }
    return true;
    }


void loginPage::signUp() {
    string n, p, un, a, q, confirmPass;
    string tempUsername;


    do {
        cout << "Enter your name (letters and spaces only) or 0 to cancel: ";
        getline(cin, n);
        if (n == "0") { cout << "Signup cancelled.\n"; return; }
        if (!isValidName(n)) cout << "Invalid name.\n";
    } while (!isValidName(n));


    bool start = true;
    while (start) {
        cout << "Enter your username (no spaces or '|' allowed and must be 8 characters or more) or 0 to cancel: ";
        getline(cin, tempUsername);
        if (tempUsername == "0") { cout << "Signup cancelled.\n"; return; }
        if (!isValidNoSpacesNoPipe(tempUsername)) { cout << "Invalid username.\n"; continue; }
        if (!userExists(tempUsername)) { cout << "Username accepted.\n"; start = false; }
        else cout << "Username already exists. Try again.\n";
    }


    do {
        cout << "Please enter your password (no spaces or '|' allowed and must be 8+ chars) or 0 to cancel: ";
        getline(cin, p);
        if (p == "0") { cout << "Signup cancelled.\n"; return; }
        if (!isValidNoSpacesNoPipe(p) || !is8Characters(p)) cout << "Invalid password.\n";
    } while (!isValidNoSpacesNoPipe(p) || !is8Characters(p));


    confirmPass.clear();
    while (confirmPass != p) {
        cout << "Please confirm password (or 0 to cancel): ";
        getline(cin, confirmPass);
        if (confirmPass == "0") { cout << "Signup cancelled.\n"; return; }
        if (!isValidNoSpacesNoPipe(confirmPass)) { cout << "Invalid confirmation.\n"; continue; }
        if (confirmPass == p) cout << "Password confirmed.\n";
        else cout << "Passwords do not match. Try again.\n";
    }


    q = oneQuestion();
    do {
        cout << "Please answer this question (or 0 to cancel): " << q;
        getline(cin, a);
        if (a == "0") { cout << "Signup cancelled.\n"; return; }
        if (!isValidNoPipe(a)) cout << "Invalid answer. No '|' allowed.\n";
    } while (!isValidNoPipe(a));


    un = tempUsername;
    user newUser(n, un, p, q, a, false, false);
    users.insert({un, newUser});

    ofstream userFile("users.txt", ios::app);
    if (userFile.is_open()) userFile << un << "|" << newUser.userToFile() << endl;
    userFile.close();

    cout << "Signup successful!\n";
}

user &loginPage::logIn() {
    string un, p;
    unordered_map<string,user>::iterator it;

    do {
        cout << "Please enter your username (or 0 to exit): ";
        cin >> un;
        if (un == "0") throw runtime_error("exit_login");
        it = users.find(un);
        if (it == users.end()) cout << "Username doesn't exist.\n";
    } while (it == users.end());

    user &currentUser = it->second;
    if (currentUser.getIsLocked()) {
        cout<<"Account Locked please wait for admin to unlock your account";
        throw runtime_error("account_locked");
    }
    char c;
    do {
        cout << "Please enter your password (or '0' to exit): ";
        cin >> p;
        if (p == "0") throw runtime_error("exit_login");
        if (p == currentUser.getPassword()) { cout << "Password confirmed.\n"; break; }
        cout << "Passwords do not match.\n1. Re-enter Password\n0. Exit to Login Menu\nChoice: ";
        cin >> c;
        switch(c) {
            case '1': break;
            case '0': throw runtime_error("exit_login");
            default: cout << "Invalid choice.\n";
        }
    } while (true);
    return currentUser;
}

bool loginPage::adminLogin() {
    string p, adminPassword;
    ifstream adminFile("admin.txt");
    if (adminFile.is_open()) adminFile >> adminPassword;

    do {
        cout << "Please enter Admin Shared Password (or 0 to exit): ";
        cin >> p;

        if (p == "0") {
            return false;
        }

        if (p == adminPassword) {
            return true;
        } else {
            cout << "Incorrect Password\n\n";
        }

    } while (true);

    return false;
}

void loginPage::loginRun() {
    loginPage instance;
    cout<<"=====WELCOME TO THIS CONSOLE BASED SOCIAL MEDIA SYSTEM=====";

    while(true) {
        instance.loadUsers();
        char c;
        cout << "\n1. Sign Up\n2. Login\n3. Forgot Password\n4. Enter Admin Panel\n0. Exit\nChoose your choice: ";
        cin >> c;
        cin.ignore();

        if (c == '1') {
            instance.signUp();

        }
        else if (c == '2') {
            try {
                user &currentUser = instance.logIn();
                messagingModule::run(currentUser,users);

            }
            catch(const runtime_error&) { cout << "Returned to main login menu.\n"; continue; }
        }
        else if (c == '3') { forgotPassword(); }
        else if (c == '4') {
            if (adminLogin()) {
                runAdminModule(users);
            }
        }
        else if (c == '0') { cout << "Exiting program.\n"; break; }
        else cout << "Invalid choice.\n";
        instance.saveUsers();
    }
}
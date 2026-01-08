#include "adminModule.h"
#include "validation.h"
#include <iostream>
#include <unordered_map>
#include "user.h"
#include <algorithm>
#include "message.h"
#include <fstream>
#include <sstream>
using namespace std;

vector<message> adminLoadMessages() {
    vector<message> loadMessages;
    string line, sndr, rec, body, isPriv;

    ifstream messFile("messages.txt", ios::in);
    if (messFile.is_open()) {
        while (getline(messFile, line)) {
            stringstream ss(line);
            vector<string> vectorRec;
            getline(ss, sndr, '|');
            getline(ss, rec, '|');
            getline(ss, body, '|');
            getline(ss, isPriv, '|');

            stringstream cs(rec);
            string r;
            while (getline(cs, r, ',')) {
                if (!r.empty()) {
                    vectorRec.push_back(r);
                }
            }
            message tempMessage(sndr, vectorRec, body);
            tempMessage.setIsPrivate(stringToBool(isPriv));
            loadMessages.push_back(tempMessage);
        }
    }
    messFile.close();
    return loadMessages;
}

string cipherPassword(const string &password) {
    string ciphered = password;
    for (char &c : ciphered) {
        c = c + 3;
    }
    return ciphered;
}

void adminPasswordChangeRequests(unordered_map<string, user> &users) {
    vector<user*> requests;

    for (auto &pair : users) {
        if (pair.second.getChangePassRequest()) {
            requests.push_back(&pair.second);
        }
    }

    if (requests.empty()) {
        cout << "No password change requests at the moment.\n";
        return;
    }

    while (true) {
        cout << "\n=== Password Change Requests ===\n";
        for (size_t i = 0; i < requests.size(); ++i) {
            cout << i + 1 << ". "
                 << requests[i]->getUsername()
                 << " (" << requests[i]->getName() << ")\n";
        }

        cout << "0. Back\n";
        cout << "Choose a user to approve: ";

        string input;
        getline(cin, input);

        if (input == "0") {
            return;
        }

        int choice;
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid input.\n";
            continue;
        }

        if (choice < 1 || choice > static_cast<int>(requests.size())) {
            cout << "Invalid selection.\n";
            continue;
        }

        user *u = requests[choice - 1];

        u->setChangePassRequest(false);
        u->setChangePassApproval(true);

        cout << "Password change approved for user: "
             << u->getUsername() << "\n";

        return;
    }
}

void adminViewMessages(unordered_map<string, user> &users, vector<message> &messages) {
    if (messages.empty()) {
        cout << "No messages found.\n";
        return;
    }

    vector<message*> filtered;
    string filterInput;
    char filterChoice;

    cout << "\nFilter Messages?\n";
    cout << "1. Filter by Sender\n2. Filter by Recipient\n0. No Filter\n";
    cout << "Choose: ";
    cin >> filterChoice;
    cin.ignore();

    if (filterChoice == '1') {
        cout << "Enter sender username or name (partial, case-insensitive, 0 to cancel): ";
        getline(cin, filterInput);
        if (filterInput == "0") return;

        string search = filterInput;
        transform(search.begin(), search.end(), search.begin(), ::tolower);

        for (auto &m : messages) {
            string senderName = m.getSender();
            auto it = users.find(senderName);
            if (it != users.end()) senderName = it->second.getName();
            transform(senderName.begin(), senderName.end(), senderName.begin(), ::tolower);

            if (senderName.find(search) != string::npos) filtered.push_back(&m);
        }
    } else if (filterChoice == '2') {
        cout << "Enter recipient username (0 to cancel): ";
        getline(cin, filterInput);
        if (filterInput == "0") return;

        for (auto &m : messages) {
            auto recipients = m.getRecipients();
            if (find(recipients.begin(), recipients.end(), filterInput) != recipients.end()) {
                filtered.push_back(&m);
            }
        }
    } else {
        for (auto &m : messages) filtered.push_back(&m);
    }

    if (filtered.empty()) {
        cout << "No messages matched.\n";
        return;
    }

    const int PAGE_SIZE = 20;
    int currentPage = 0;

    while (true) {
        int totalPages = (filtered.size() + PAGE_SIZE - 1) / PAGE_SIZE;
        int start = currentPage * PAGE_SIZE;
        int end = min(start + PAGE_SIZE, (int)filtered.size());

        cout << "\n=== Admin: Messages Page " << (currentPage + 1) << "/" << totalPages << " ===\n";
        for (int i = start; i < end; ++i) {
            auto m = filtered[i];


            string senderName = m->getSender();
            auto itSender = users.find(senderName);
            if (itSender != users.end()) senderName = itSender->second.getUsername();
            else senderName = "DELETED USER";

            cout << (i - start + 1) << ". From: " << senderName << " | To: ";

            auto recipients = m->getRecipients();
            if (recipients.empty()) {
                cout << "(No recipients)";
            } else {
                for (size_t r = 0; r < recipients.size(); ++r) {
                    string recName = recipients[r];
                    if (users.find(recName) == users.end()) recName = "DELETED USER";
                    cout << recName;
                    if (r + 1 < recipients.size()) cout << ", ";
                }
            }

            cout << "\n    " << m->getBody() << "\n";
        }

        cout << "\nOptions: n-Next, p-Prev, d-Delete, 0-Back\n";
        cout << "Enter choice or message number for delete: ";
        string input;
        getline(cin, input);

        if (input == "0") return;

        if (input == "n") {
            if (currentPage + 1 < totalPages) currentPage++;
            else cout << "Already at last page.\n";
            continue;
        }

        if (input == "p") {
            if (currentPage > 0) currentPage--;
            else cout << "Already at first page.\n";
            continue;
        }

        if (input == "d") {
            cout << "Enter message number to delete (0 to cancel): ";
            string numStr;
            getline(cin, numStr);
            if (numStr == "0") continue;

            int msgNum;
            try { msgNum = stoi(numStr); } catch (...) { cout << "Invalid.\n"; continue; }

            int filteredIndex = start + msgNum - 1;
            if (msgNum < 1 || filteredIndex >= end) { cout << "Invalid message number.\n"; continue; }

            message *msgPtr = filtered[filteredIndex];

            cout << "Are you sure you want to delete this message? (y/n): ";
            string confirm;
            getline(cin, confirm);
            if (confirm != "y" && confirm != "Y") continue;

            auto itOrig = find_if(messages.begin(), messages.end(),
                                  [msgPtr](const message &m) { return &m == msgPtr; });
            if (itOrig != messages.end()) messages.erase(itOrig);

            ofstream out("messages.txt", ios::trunc);
            for (auto &m : messages) out << m.messageToFile() << "\n";

            cout << "Message deleted.\n";

            filtered.clear();
            if (filterChoice == '1') {
                string search = filterInput;
                transform(search.begin(), search.end(), search.begin(), ::tolower);
                for (auto &m : messages) {
                    string senderName = m.getSender();
                    auto it = users.find(senderName);
                    if (it != users.end()) senderName = it->second.getName();
                    transform(senderName.begin(), senderName.end(), senderName.begin(), ::tolower);
                    if (senderName.find(search) != string::npos) filtered.push_back(&m);
                }
            } else if (filterChoice == '2') {
                for (auto &m : messages) {
                    auto recs = m.getRecipients();
                    if (find(recs.begin(), recs.end(), filterInput) != recs.end()) filtered.push_back(&m);
                }
            } else {
                for (auto &m : messages) filtered.push_back(&m);
            }

            totalPages = (filtered.size() + PAGE_SIZE - 1) / PAGE_SIZE;
            if (currentPage >= totalPages) currentPage = max(0, totalPages - 1);
            continue;
        }
    }
}

void adminDeleteUser(unordered_map<string, user> &users, const string &username) {
    auto it = users.find(username);

    if (it == users.end()) {
        cout << "User not found.\n";
        return;
    }

    cout << "\nAre you sure you want to delete user '"
         << username << "'? (y/n, 0 to cancel): ";

    string choice;
    getline(cin, choice);

    if (choice == "0" || choice == "n" || choice == "N") {
        cout << "Deletion cancelled.\n";
        return;
    }

    if (choice != "y" && choice != "Y") {
        cout << "Invalid input. Cancelled.\n";
        return;
    }

    /* 1️⃣ Remove this user from EVERYONE ELSE'S connections */
    for (auto &pair : users) {
        vector<string> &conns = pair.second.getConnections();
        conns.erase(
            remove(conns.begin(), conns.end(), username),
            conns.end()
        );
    }

    /* 2️⃣ Erase user from the map */
    users.erase(it);

    cout << "User deleted successfully.\n";
}

void showUserModule(unordered_map<string,user> &users, vector<message> &messages) {
    char choice;
    bool showing = true;
    while (showing) {
        cout << "\n=== Admin Module ===\n";
        cout << "1. View Users\n";
        cout << "2. Change Password Requests\n";
        cout << "3. Exit\n";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case '1':
                adminViewUsers(users,messages);
                break;

            case '2':
                adminPasswordChangeRequests(users);
                break;

            case '3':
                showing = false;
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }
}

void changeAdminPassword() {
    const string filename = "admin.txt";
    string currentPassword, newPass1, newPass2;

    ifstream fileIn(filename);
    string storedPassword;
    if (fileIn.is_open()) {
        getline(fileIn, storedPassword);
        fileIn.close();
    } else {
        cerr << "Error reading admin password file.\n";
        return;
    }

    cout << "Enter current admin password (0 to cancel): ";
    getline(cin, currentPassword);
    if (currentPassword == "0") {
        cout << "Cancelled.\n";
        return;
    }

    if (currentPassword != storedPassword) {
        cout << "Incorrect password. Change aborted.\n";
        return;
    }

    do {
        cout << "Enter new password (0 to cancel): ";
        getline(cin, newPass1);
        if (newPass1 == "0") {
            cout << "Cancelled.\n";
            return;
        }

        cout << "Re-enter new password: ";
        getline(cin, newPass2);
        if (newPass2 == "0") {
            cout << "Cancelled.\n";
            return;
        }

        if (newPass1 != newPass2) {
            cout << "Passwords do not match. Try again.\n";
        }

    } while (newPass1 != newPass2);

    ofstream fileOut(filename, ios::trunc);
    if (fileOut.is_open()) {
        fileOut << newPass1 << endl;
        fileOut.close();
        cout << "Admin password updated successfully!\n";
    } else {
        cerr << "Error writing admin password file.\n";
    }
}

void adminModifyUser(unordered_map<string, user> &users, user &target, vector<message> &messages) {
    char choice;

    while (true) {
        cout << "\n=== Admin: Modify User ===\n";
        cout << "1. Change Name\n";
        cout << "2. Change Username\n";
        cout << "3. Change Description\n";
        cout << "4. Add Personal Connection\n";
        cout << "5. Remove Personal Connection\n";
        cout << "0. Back\n";
        cout << "Choose an option: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case '0':
                return;

            case '1': {
                string newName;
                do {
                    cout << "Enter new name (0 to cancel): ";
                    getline(cin, newName);

                    if (newName == "0") return;

                    if (!isValidName(newName)) {
                        cout << "Invalid name.\n";
                    }
                } while (!isValidName(newName));

                target.setName(newName);
                cout << "Name updated successfully.\n";
                break;
            }

            case '2': {
                string newUsername;
                string oldUsername = target.getUsername();

                do {
                    cout << "Enter new username (0 to cancel): ";
                    getline(cin, newUsername);

                    if (newUsername == "0") return;

                    if (!isValidNoSpacesNoPipe(newUsername)||!is8Characters(newUsername)) {
                        cout << "Invalid username.\n";
                        continue;
                    }

                    if (users.find(newUsername) != users.end()) {
                        cout << "Username already exists.\n";
                        continue;
                    }

                    break;
                } while (true);

                user updatedUser = target;
                updatedUser.setUsername(newUsername);
                string newSender;
                vector<string> tempRec;

                for (auto &msg : messages) {

                    if (msg.getSender() == oldUsername) {
                        msg.setSender(newUsername);
                    }


                    vector<string> recs = msg.getRecipients();
                    bool changed = false;

                    for (auto &r : recs) {
                        if (r == oldUsername) {
                            r = newUsername;
                            changed = true;
                        }
                    }

                    if (changed) {
                        msg.setRecipients(recs);
                    }
                }

                for (auto &pair : users) {
                    auto &conns = pair.second.getConnections();
                    for (auto &c : conns) {
                        if (c == oldUsername) {
                            c = newUsername;
                        }
                    }
                }

                users.erase(oldUsername);
                users.insert({newUsername, updatedUser});

                cout << "Username updated successfully.\n";
                cout << "Returning to user list to prevent pointer issues.\n";
                return;
            }

            case '3': {
                string newDesc;
                do {
                    cout << "Enter new description (0 to cancel): ";
                    getline(cin, newDesc);

                    if (newDesc == "0") return;

                    if (!isValidNoPipe(newDesc)) {
                        cout << "Invalid description.\n";
                    }
                } while (!isValidNoPipe(newDesc));

                target.setDescription(newDesc);
                cout << "Description updated successfully.\n";
                break;
            }

            case '4': {
                string uname;
                cout << "Enter username to add as connection (0 to cancel): ";
                getline(cin, uname);

                if (uname == "0") break;

                if (uname == target.getUsername()) {
                    cout << "User cannot add themselves.\n";
                    break;
                }

                if (users.find(uname) == users.end()) {
                    cout << "User does not exist.\n";
                    break;
                }

                auto &conns = target.getConnections();
                if (find(conns.begin(), conns.end(), uname) != conns.end()) {
                    cout << "User already in connections.\n";
                    break;
                }

                target.addConnections(uname);
                cout << "Connection added successfully.\n";
                break;
            }

            case '5': {
                auto &conns = target.getConnections();

                if (conns.empty()) {
                    cout << "User has no connections.\n";
                    break;
                }

                cout << "\nCurrent Connections:\n";
                for (size_t i = 0; i < conns.size(); ++i) {
                    cout << i + 1 << ". " << conns[i] << '\n';
                }

                cout << "Enter username to remove (0 to cancel): ";
                string uname;
                getline(cin, uname);

                if (uname == "0") break;

                auto it = find(conns.begin(), conns.end(), uname);
                if (it == conns.end()) {
                    cout << "User not found in connections.\n";
                    break;
                }

                conns.erase(it);
                cout << "Connection removed successfully.\n";
                break;
            }

            default:
                cout << "Invalid choice.\n";
                break;
        }
    }
}

void adminViewUsers(unordered_map<string, user> &users, vector<message> &messages) {
    if (users.empty()) {
        cout << "No registered users.\n";
        return;
    }

    vector<user*> filteredList;
    for (auto &pair : users) filteredList.push_back(&pair.second);

    const int PAGE_SIZE = 20;
    int currentPage = 0;

    while (true) {
        int totalPages = (filteredList.size() + PAGE_SIZE - 1) / PAGE_SIZE;
        int start = currentPage * PAGE_SIZE;
        int end = min(start + PAGE_SIZE, (int)filteredList.size());

        cout << "\n=== Admin: View Users ===\n";
        cout << "Page " << (currentPage + 1) << " of " << totalPages << "\n\n";

        for (int i = start; i < end; ++i) {
            cout << (i - start + 1) << ". "
                 << filteredList[i]->getUsername()
                 << " (" << filteredList[i]->getName() << ")\n";
        }

        cout << "\nOptions:\n";
        cout << "n - Next page\np - Previous page\n";
        cout << "s - Search by username\n0 - Back\n";
        cout << "Choose a user number or option: ";

        string input;
        getline(cin, input);

        if (input == "0") return;

        if (input == "n") {
            if (currentPage + 1 < totalPages) currentPage++;
            else cout << "Already at last page.\n";
            continue;
        }

        if (input == "p") {
            if (currentPage > 0) currentPage--;
            else cout << "Already at first page.\n";
            continue;
        }

        if (input == "s") {
            cout << "Enter username to search (partial, case-insensitive, 0 to cancel): ";
            string search;
            getline(cin, search);

            if (search == "0") continue;

            string lowerSearch = search;
            transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);

            filteredList.clear();
            for (auto &pair : users) {
                string uname = pair.second.getUsername();
                string unameLower = uname;
                transform(unameLower.begin(), unameLower.end(), unameLower.begin(), ::tolower);
                if (unameLower.find(lowerSearch) != string::npos) {
                    filteredList.push_back(&pair.second);
                }
            }

            if (filteredList.empty()) {
                cout << "No users matched your search.\n";
                for (auto &pair : users) filteredList.push_back(&pair.second);
            }

            currentPage = 0;
            continue;
        }


        int choice;
        try { choice = stoi(input); } catch (...) {
            cout << "Invalid input.\n";
            continue;
        }

        int index = start + choice - 1;
        if (choice < 1 || index >= end) {
            cout << "Invalid selection.\n";
            continue;
        }

        user *u = filteredList[index];

        cout << "\n=== User Details ===\n";
        cout << "Username: " << u->getUsername() << '\n';
        cout << "Name: " << u->getName() << '\n';
        cout << "Description: " << u->getDescription() << '\n';
        cout << "Password (ciphered): " << cipherPassword(u->getPassword()) << '\n';
        cout << "Account Locked: " << (u->getIsLocked() ? "Yes" : "No") << '\n';

        cout << "Personal Connections:\n";
        if (u->getConnections().empty()) cout << "  (none)\n";
        else for (auto &c : u->getConnections()) cout << "  - " << c << '\n';

        cout << "\nOptions:\n";
        cout << "1. Modify user\n2. Delete user\n3. Lock/Unlock user\n0. Back to user list\n";
        cout << "Choose an option: ";

        char adminChoice;
        cin >> adminChoice;
        cin.ignore();

        switch (adminChoice) {
            case '0': break;
            case '1': adminModifyUser(users, *u, messages); return;
            case '2': adminDeleteUser(users, u->getUsername()); return;
            case '3':
                u->setIsLocked(!u->getIsLocked());
                cout << "User " << u->getUsername() << " is now "
                     << (u->getIsLocked() ? "LOCKED.\n" : "UNLOCKED.\n");
                break;
            default: cout << "Invalid choice.\n"; break;
        }
    }
}

void saveMessages(vector<message> &messages) {
    ofstream messagesFile("messages.txt");
    if (messagesFile.is_open()) {
        for (auto it: messages) {
            messagesFile<<it.messageToFile()<<endl;
        }
    }
}

void runAdminModule(std::unordered_map<std::string, user> &users) {
    char choice;
    bool adminLoggedIn = true;
    while (adminLoggedIn) {
        vector<message> messages = adminLoadMessages();
        cout << "\n=== Admin Module ===\n";
        cout << "1. Users Module\n";
        cout << "2. Messages Module\n";
        cout << "3. Change Admin Password\n";
        cout<< "4. Exit\n";
        cout << "Choose an option: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case '1':
                showUserModule(users,messages);
                saveMessages(messages);
                break;

            case '2':
                adminViewMessages(users,messages);
                saveMessages(messages);
                break;

            case '3':
                changeAdminPassword();
                break;

            case '4':
                cout<<"Bye Admin!!";
                adminLoggedIn = false;
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }
}


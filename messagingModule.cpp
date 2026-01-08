#include <iostream>
#include <fstream>
#include "message.h"
#include "user.h"
#include "messagingModule.h"
#include <sstream>
#include <algorithm>
#include "validation.h"
#include <vector>

using namespace std;

vector<message> messagingModule::allMessages;

vector<message> messagingModule::allAnnouncements;

void messagingModule::browseSendMessage(string sender, vector<string> rec) {
    string body;
    do {
        cout << "Enter message body:\n";
        getline(cin, body);
        if (body.empty()) cout << "Message cannot be empty.\n";
    } while (body.empty());


    message tempMessage(sender, rec, body);
    tempMessage.setIsPrivate(true);

    ofstream messFile("messages.txt", ios::app);
    if (messFile.is_open()) {
        messFile << tempMessage.messageToFile() << endl;
        messFile.close();
        cout << "Message sent!\n";
    } else {
        cerr << "Error opening messages.txt for writing.\n";
    }
}

void messagingModule::sendMessage(user &currentUser, unordered_map<string, user> &users, string id) {
    string rec, body;
    bool isPriv;
    vector<string> vectorRec;

    if (id == "private") {
        isPriv = true;
        while (true) {
            cout << "Enter recipient username (0 to cancel): ";
            getline(cin, rec);

            if (rec == "0") {
                cout << "Message cancelled.\n";
                return;
            }
            if (rec == currentUser.getUsername()) {
                cout << "The user may not be the recipient\n";
                continue;
            }

            auto it = users.find(rec);
            if (it == users.end()) {
                cout << "User does not exist. Try again.\n";
            } else {
                vectorRec.push_back(rec);
                break;
            }
        }
    } else if (id == "group") {
        isPriv = false;
        int count = 1;
        for (auto it:currentUser.getConnections()) {
            cout<<count<<". "<<it<<"\n";
            count++;
        }
        cout << "Enter recipient usernames one by one (type 'finish' to stop, '0' to cancel):\n";
        while (true) {
            cout << "Recipient username: ";
            getline(cin, rec);

            if (rec == "0") {
                cout << "Message cancelled.\n";
                return;
            }
            if (rec == "finish") break;

            if (rec == currentUser.getUsername()) {
                cout << "The user may not be the recipient\n";
                continue;
            }
            if (find(vectorRec.begin(), vectorRec.end(), rec) != vectorRec.end()) {
                cout << "Recipient already added.\n";
                continue;
            }

            auto it = users.find(rec);
            if (it == users.end()) {
                cout << "User does not exist. Try again.\n";
                continue;
            }

            const vector<string> &tempConns = currentUser.getConnections();
            if (find(tempConns.begin(), tempConns.end(), rec) == tempConns.end()) {
                cout << "User is not in Personal Connections.\n";
                continue;
            }

            vectorRec.push_back(rec);
        }

        if (vectorRec.empty()) {
            cout << "No recipients added. Message cancelled.\n";
            return;
        }
    }

    do {
        cout << "Enter message body:\n";
        getline(cin, body);
        if (body.empty()) cout << "Message cannot be empty.\n";
    } while (body.empty());


    message tempMessage(currentUser.getUsername(), vectorRec, body);
    tempMessage.setIsPrivate(isPriv);

    ofstream messFile("messages.txt", ios::app);
    if (messFile.is_open()) {
        messFile << tempMessage.messageToFile() << endl;
        messFile.close();
        cout << "Message sent!\n";
    } else {
        cerr << "Error opening messages.txt for writing.\n";
    }
}

void messagingModule::announceMessage(user &currentUser) {
    string body;


    do {
        cout << "Enter announcement message (0 to cancel):\n";
        getline(cin, body);

        if (body == "0") {
            cout << "Announcement cancelled.\n";
            return;
        }

        if (body.empty()) {
            cout << "Announcement cannot be empty.\n";
        }
    } while (body.empty());


    message announcement(currentUser.getUsername(), body);

    ofstream file("announcements.txt", ios::app);
    if (file.is_open()) {
        file << announcement.announcementToFile() << endl;
        file.close();
        cout << "Announcement posted successfully!\n";
    } else {
        cerr << "Error opening announcements.txt\n";
    }
}

void messagingModule::loadAnnouncements() {
    allAnnouncements.clear();

    string line, sndr, body, rep;

    ifstream annFile("announcements.txt", ios::in);
    if (annFile.is_open()) {
        while (getline(annFile, line)) {
            stringstream ss(line);

            getline(ss, sndr, '|');
            getline(ss, rep, '|');
            getline(ss, body, '|');

            message tempAnnouncement(sndr, body);
            tempAnnouncement.setRepliedTo(rep);
            allAnnouncements.push_back(tempAnnouncement);
        }
        annFile.close();
    }
}

void messagingModule::loadMessages() {
    allMessages.clear();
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

            allMessages.push_back(tempMessage);
        }
    }
    messFile.close();
}

void messagingModule::viewPrivateInbox(user &currentUser) {
    vector<message> inbox;
    vector<string> senders;

    for (auto it : allMessages) {
        if (it.getIsPrivate()) {
            for (auto i:it.getRecipients()) {
                if (i==currentUser.getUsername()) {
                    inbox.push_back(it);
                }
            }
        }
    }

    for (auto msg : inbox) {
        if (find(senders.begin(), senders.end(), msg.getSender()) == senders.end()) {
            senders.push_back(msg.getSender());
        }
    }

    if (senders.empty()) {
        cout << "Inbox is empty.\n";
        return;
    }

    cout << "\nInbox:\n";
    for (size_t i = 0; i < senders.size(); ++i) {
        cout << i + 1 << ". " << senders[i] << '\n';
    }

    int choice;
    cout << "Choose a sender (0 to cancel): ";
    cin >> choice;
    cin.ignore();

    if (choice == 0) {
        cout << "Cancelled.\n";
        return;
    }

    if (choice < 1 || choice > static_cast<int>(senders.size())) {
        cout << "Invalid choice.\n";
        return;
    }

    string target = senders[choice - 1];

    cout << "\nMessages from " << target << ":\n";
    for (auto i : inbox) {
        if (i.getSender() == target) {
            cout << "[" << target << "] " << i.getBody() << '\n';
        }
    }

    char action;
    cout << "\n0. Back\n1. Reply\nChoose an option: ";
    cin >> action;
    cin.ignore();

    if (action == '1') {
        reply(currentUser.getUsername(), {target}, true);
    }
}

void messagingModule::viewGroupInbox(user &currentUser) {
    vector<message> inbox;
    vector<string> senders;

    for (auto &msg : allMessages) {
        if (!msg.getIsPrivate()) {
            for (auto &rec : msg.getRecipients()) {
                if (rec == currentUser.getUsername()) {
                    inbox.push_back(msg);

                    if (find(senders.begin(), senders.end(), msg.getSender()) == senders.end()) {
                        senders.push_back(msg.getSender());
                    }
                    break;
                }
            }
        }
    }

    if (senders.empty()) {
        cout << "No group messages.\n";
        return;
    }

    cout << "\n=== Group Inbox ===\n";
    for (size_t i = 0; i < senders.size(); ++i) {
        cout << i + 1 << ". " << senders[i] << '\n';
    }

    int choice;
    cout << "Choose a sender (0 to cancel): ";
    cin >> choice;
    cin.ignore();

    if (choice == 0 || choice < 1 || choice > static_cast<int>(senders.size())) {
        cout << "Cancelled.\n";
        return;
    }

    string targetSender = senders[choice - 1];

    cout << "\n=== Messages from " << targetSender << " ===\n";
    for (auto &msg : inbox) {
        if (msg.getSender() == targetSender) {
            cout << "[" << targetSender << " -> ";
            for (size_t i = 0; i < msg.getRecipients().size(); ++i) {
                cout << msg.getRecipients()[i];
                if (i + 1 < msg.getRecipients().size()) cout << ", ";
            }
            cout << "] " << msg.getBody() << '\n';
        }
    }

    char action;
    cout << "\n0. Back\n1. Reply\nChoose an option: ";
    cin >> action;
    cin.ignore();

    if (action == '1') {
        vector<string> replyRecipients;
        for (auto &rec : inbox) {
            if (rec.getSender() == targetSender) {
                for (auto &r : rec.getRecipients()) {
                    if (r != currentUser.getUsername() &&
                        find(replyRecipients.begin(), replyRecipients.end(), r) == replyRecipients.end()) {
                        replyRecipients.push_back(r);
                    }
                }

                if (rec.getSender() != currentUser.getUsername() &&
                    find(replyRecipients.begin(), replyRecipients.end(), rec.getSender()) == replyRecipients.end()) {
                    replyRecipients.push_back(rec.getSender());
                }
            }
        }

        reply(currentUser.getUsername(), replyRecipients, false);
    }
}

void messagingModule::viewSentPrivate(user &currentUser) {
    std::vector<message> sentMessages;

    for (auto &msg : allMessages) {
        if (msg.getIsPrivate() && msg.getSender() == currentUser.getUsername()) {
            sentMessages.push_back(msg);
        }
    }

    if (sentMessages.empty()) {
        std::cout << "\nYou have no sent private messages.\n";
        return;
    }

    std::cout << "\n=== Sent Private Messages ===\n";
    for (auto &msg : sentMessages) {
        std::cout << "[To: ";
        for (size_t i = 0; i < msg.getRecipients().size(); ++i) {
            std::cout << msg.getRecipients()[i];
            if (i + 1 < msg.getRecipients().size()) std::cout << ", ";
        }
        std::cout << "] " << msg.getBody() << "\n";
    }
}

void messagingModule::viewSentGroup(user &currentUser) {
    std::vector<message> sentMessages;

    for (auto &msg : allMessages) {
        if (!msg.getIsPrivate() && msg.getSender() == currentUser.getUsername()) {
            sentMessages.push_back(msg);
        }
    }

    if (sentMessages.empty()) {
        std::cout << "\nYou have no sent group messages.\n";
        return;
    }

    std::cout << "\n=== Sent Group Messages ===\n";
    for (auto &msg : sentMessages) {
        std::cout << "[To: ";
        for (size_t i = 0; i < msg.getRecipients().size(); ++i) {
            std::cout << msg.getRecipients()[i];
            if (i + 1 < msg.getRecipients().size()) std::cout << ", ";
        }
        std::cout << "] " << msg.getBody() << "\n";
    }
}

void messagingModule::viewAnnouncements(user &currentUser) {
    if (allAnnouncements.empty()) {
        cout << "No announcements available.\n";
        return;
    }

    cout << "\n=== Announcements ===\n";

    int index = 1;
    for (auto ann : allAnnouncements) {
        string label;
        if (!ann.getRepliedTo().empty()) {
            label = ann.getSender() +" -> " +  ann.getRepliedTo();
        }
        else {
            label = ann.getSender();
        }
        cout << index++ << ". "
             << "[" << label << "] "
             << ann.getBody() << '\n';
    }

    cout << "\n0. Back\n";
    cout << "Choose an announcement to reply to: ";

    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 0 || choice < 1 || choice > allAnnouncements.size()) {
        cout << "Back.\n";
        return;
    }

    message targetAnn = allAnnouncements[choice-1];
    cout<<targetAnn.getSender()<<targetAnn.getRepliedTo()<<targetAnn.getBody()<<'\n';
    string snippet = targetAnn.getBody().substr(0, min<size_t>(20, targetAnn.getBody().size())); + "...";

    replyToAnnouncement(currentUser.getUsername(),snippet);
}



void messagingModule::reply(string sender, vector<string> recipients, bool b) {
    string body;
    do {
        cout << "Enter message body:\n";
        getline(cin, body);
        if (body.empty()) cout << "Message cannot be empty.\n";
    } while (body.empty());

    message tempMessage(sender, recipients, body);
    tempMessage.setIsPrivate(b);

    ofstream messFile("messages.txt", ios::app);
    if (messFile.is_open()) {
        messFile << tempMessage.messageToFile() << endl;
        messFile.close();
        cout << "Reply sent!\n";
    } else {
        cerr << "Error opening messages.txt for writing.\n";
    }
}

void messagingModule::replyToAnnouncement(string sender, string rep) {
    string body;

    while (true) {
        cout << "Enter reply body (0 to cancel):\n";
        getline(cin, body);

        if (body == "0") {
            cout << "Reply cancelled.\n";
            return;
        }

        if (!body.empty()) {
            break;
        }
        cout << "Reply to announcement cannot be empty.\n";
    }

    message tempMessage(sender, body);
    tempMessage.setRepliedTo(rep);

    ofstream annFile("announcements.txt", ios::app);
    if (annFile.is_open()) {
        annFile << tempMessage.announcementToFile() << endl;
        annFile.close();
        cout << "Replied to announcement successfully!\n";
    } else {
        cerr << "Error opening announcements.txt for writing.\n";
    }
}

void messagingModule::modifyPersonalContents(user &currentUser) {
        char choice;
        string password;

        cout << "\n=== Modify Personal Contents ===\n";
        cout << "1. Change Name\n";
        cout << "2. Change Description\n";
        cout << "0. Back\n";
        cout << "Choose an option: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case '0':
                return;

            case '1': {
                string newName;

                cout << "Enter your password to confirm (Enter 0 to cancel): ";
                getline(cin, password);

                if (password=="0") {
                    cout << "Cancelled.\n";
                    return;
                }

                if (password!=currentUser.getPassword()) {
                    cout << "Incorrect password. Changes cancelled.\n";
                    return;
                }

                do {
                    cout << "Enter new name (Enter 0 to cancel): ";
                    getline(cin, newName);

                    if (newName=="0") {
                        cout << "Cancelled.\n";
                        return;
                    }

                    if (newName.empty()||!isValidName(newName)) {
                        cout << "Invalid Name.\n";
                    }
                } while (newName.empty()||!isValidName(newName));

                currentUser.setName(newName);
                cout << "Name updated successfully!\n";
                break;
            }

            case '2': {

                string newDesc;

                cout << "Enter your password to confirm (Enter 0 to cancel): ";
                getline(cin, password);

                if (password=="0") {
                    cout << "Cancelled.\n";
                    return;
                }

                if (password!=currentUser.getPassword()) {
                    cout << "Incorrect password. Changes cancelled.\n";
                    return;
                }

                do {
                    cout << "Enter new description (Enter 0 to cancel): ";
                    getline(cin, newDesc);

                    if (newDesc=="0") {
                        cout << "Cancelled.\n";
                        return;
                    }

                    if (newDesc.empty()||!isValidNoPipe(newDesc)) {
                        cout << "Invalid Description.\n";
                    }
                } while (newDesc.empty()||!isValidNoPipe(newDesc));

                currentUser.setDescription(newDesc);
                cout << "Description updated successfully!\n";
                break;
            }

            default:
                cout << "Invalid choice.\n";
                break;
        }
    }

void messagingModule::modifyAccountSecurity(user &currentUser) {
    char choice;
    string oldPassword;

    cout << "\n=== Modify Account Security ===\n";
    cout << "1. Change Password\n";
    cout << "2. Change Security Answer\n";
    cout << "0. Back\n";
    cout << "Choose an option: ";

    cin >> choice;
    cin.ignore();

    switch (choice) {
        case '0':
            return;

        case '1': {
            string newPass1, newPass2;

            cout << "Enter old password (Enter 0 to cancel: ";
            getline(cin, oldPassword);

            if (oldPassword=="0") {
                cout << "Cancelled.\n";
                return;
            }

            if (oldPassword != currentUser.getPassword()) {
                cout << "Incorrect password. Changes cancelled.\n";
                return;
            }

            do {
                cout << "Enter new password (Enter 0 to cancel): ";
                getline(cin, newPass1);
                if (newPass1 == "0") {
                    cout<<"Cancelled.\n";
                    return;
                }

                cout << "Re-enter new password (Enter 0 to cancel): ";
                getline(cin, newPass2);
                if (newPass2 == "0") {
                    cout<<"Cancelled.\n";
                    return;
                }

                if (newPass1.empty() ||
                    newPass2.empty() ||
                    newPass1 != newPass2 ||
                    !is8Characters(newPass1) ||
                    !isValidNoPipe(newPass1)) {
                    cout << "Invalid or mismatched passwords.\n";
                }

            } while (newPass1.empty() ||
                     newPass2.empty() ||
                     newPass1 != newPass2 ||
                     !is8Characters(newPass1) ||
                     !isValidNoPipe(newPass1));

            currentUser.setPassword(newPass1);
            cout << "Password updated successfully!\n";
            break;
        }

        case '2': {
            string newAns1, newAns2;

            cout << "Enter your password to confirm (Enter 0 to cancel): ";
            getline(cin, oldPassword);

            if (oldPassword=="0") {
                cout << "Cancelled.\n";
                return;
            }

            if (oldPassword != currentUser.getPassword()) {
                cout << "Incorrect password. Changes cancelled.\n";
                return;
            }

            do {
                cout<<currentUser.getSecQ()<<endl;
                cout << "Enter new security answer (Enter 0 to cancel): ";
                getline(cin, newAns1);

                if (newAns1=="0") {
                    cout << "Cancelled.\n";
                    return;
                }

                cout << "Re-enter new security answer (Enter 0 to Cancel): ";
                getline(cin, newAns2);

                if (newAns2=="0") {
                    cout << "Cancelled.\n";
                    return;
                }

                if (newAns1.empty() ||
                    newAns2.empty() ||
                    newAns1 != newAns2 ||
                    !isValidNoPipe(newAns1)) {
                    cout << "Invalid or mismatched security answers.\n";
                }

            } while (newAns1.empty() ||
                     newAns2.empty() ||
                     newAns1 != newAns2 ||
                     !isValidNoPipe(newAns1));

            currentUser.setSecA(newAns1);
            cout << "Security answer updated successfully!\n";
            break;
        }

        default:
            cout << "Invalid choice.\n";
            break;
    }
}

void messagingModule::modifyPersonalConnections(user &currentUser,
                                                unordered_map<string, user> &users) {
    const int PAGE_SIZE = 20;
    char choice;

    cout << "\n=== Modify Personal Connections ===\n";
    cout << "1. Add Personal Connection\n";
    cout << "2. View Personal Connections\n";
    cout << "3. Remove Personal Connection\n";
    cout << "4. View Users Who Added You\n";
    cout << "0. Back\n";
    cout << "Choose an option: ";

    cin >> choice;
    cin.ignore();

    switch (choice) {
        case '0':
            return;

        case '1': {
    vector<string> available;

    for (auto &pair : users) {
        const string &uname = pair.first;
        if (uname == currentUser.getUsername()) continue;

        bool alreadyConnected = false;
        for (const auto &c : currentUser.getConnections()) {
            if (c == uname) {
                alreadyConnected = true;
                break;
            }
        }

        if (!alreadyConnected) available.push_back(uname);
    }

    if (available.empty()) {
        cout << "No users available to add.\n";
        return;
    }

    int page = 0;
    int totalPages = (available.size() + PAGE_SIZE - 1) / PAGE_SIZE;

    while (true) {
        int start = page * PAGE_SIZE;
        int end = min(start + PAGE_SIZE, (int)available.size());

        cout << "\n=== Available Users (Page "
             << page + 1 << "/" << totalPages << ") ===\n";

        for (int i = start; i < end; ++i) {
            cout << "- " << available[i] << '\n';
        }

        cout << "\nOptions: n-next, p-prev, 0-back\n";
        cout << "Enter username to add: ";

        string input;
        getline(cin, input);

        if (input == "0") return;
        if (input == "n") {
            if (page + 1 < totalPages) page++;
            else cout << "Already at last page.\n";
            continue;
        }
        if (input == "p") {
            if (page > 0) page--;
            else cout << "Already at first page.\n";
            continue;
        }

        bool exists = false;
        for (const auto &c : currentUser.getConnections()) {
            if (c == input) { exists = true; break; }
        }
        if (exists) {
            cout << "You are already connected with this user.\n";
            continue;
        }

        if (users.find(input) == users.end()) {
            cout << "User does not exist.\n";
            continue;
        }

        currentUser.addConnections(input);
        cout << "Personal connection added successfully!\n";
        return;
    }
}

        case '2': {
            const auto &conns = currentUser.getConnections();
            if (conns.empty()) {
                cout << "You have no personal connections.\n";
                return;
            }

            int page = 0;
            int totalPages = (conns.size() + PAGE_SIZE - 1) / PAGE_SIZE;

            while (true) {
                int start = page * PAGE_SIZE;
                int end = min(start + PAGE_SIZE, (int)conns.size());

                cout << "\n=== Your Personal Connections (Page "
                     << page + 1 << "/" << totalPages << ") ===\n";

                for (int i = start; i < end; ++i) {
                    cout << "- " << conns[i] << '\n';
                }

                cout << "\nOptions: n-next, p-prev, 0-back\n";
                string input;
                getline(cin, input);

                if (input == "0") return;
                if (input == "n" && page + 1 < totalPages) page++;
                else if (input == "p" && page > 0) page--;
            }
        }

        case '3': {
            auto &conns = currentUser.getConnections();
            if (conns.empty()) {
                cout << "You have no personal connections to remove.\n";
                return;
            }

            int page = 0;
            int totalPages = (conns.size() + PAGE_SIZE - 1) / PAGE_SIZE;

            while (true) {
                int start = page * PAGE_SIZE;
                int end = min(start + PAGE_SIZE, (int)conns.size());

                cout << "\n=== Remove Personal Connection (Page "
                     << page + 1 << "/" << totalPages << ") ===\n";

                for (int i = start; i < end; ++i) {
                    cout << "- " << conns[i] << '\n';
                }

                cout << "\nOptions: n-next, p-prev, 0-back\n";
                cout << "Enter username to remove: ";

                string input;
                getline(cin, input);

                if (input == "0") return;
                if (input == "n" && page + 1 < totalPages) { page++; continue; }
                if (input == "p" && page > 0) { page--; continue; }

                auto it = find(conns.begin(), conns.end(), input);
                if (it == conns.end()) {
                    cout << "User not found in your connections.\n";
                    continue;
                }

                conns.erase(it);
                cout << "Personal connection removed successfully!\n";
                return;
            }
        }

        case '4': {
            vector<string> addedYou;

            for (auto &pair : users) {
                auto &theirConns = pair.second.getConnections();
                if (find(theirConns.begin(),
                         theirConns.end(),
                         currentUser.getUsername()) != theirConns.end()) {
                    addedYou.push_back(pair.first);
                }
            }

            if (addedYou.empty()) {
                cout << "No users have added you.\n";
                return;
            }

            int page = 0;
            int totalPages = (addedYou.size() + PAGE_SIZE - 1) / PAGE_SIZE;

            while (true) {
                int start = page * PAGE_SIZE;
                int end = min(start + PAGE_SIZE, (int)addedYou.size());

                cout << "\n=== Users Who Added You (Page "
                     << page + 1 << "/" << totalPages << ") ===\n";

                for (int i = start; i < end; ++i) {
                    cout << "- " << addedYou[i] << '\n';
                }

                cout << "\nOptions: n-next, p-prev, 0-back\n";
                string input;
                getline(cin, input);

                if (input == "0") return;
                if (input == "n" && page + 1 < totalPages) page++;
                else if (input == "p" && page > 0) page--;
            }
        }

        default:
            cout << "Invalid choice.\n";
            break;
    }
}


void messagingModule::browseUsers(user &currentUser,
                                  unordered_map<string, user> &users) {
    const int PAGE_SIZE = 20;
    char choice;
    bool browsing = true;

    while (browsing) {
        cout << "\n=== Browse Users ===\n";
        cout << "1. View all users\n";
        cout << "2. Search users by name\n";
        cout << "0. Back to main menu\n";
        cout << "Choose an option: ";

        cin >> choice;
        cin.ignore();

        vector<user*> filteredUsers;

        switch (choice) {
            case '0':
                browsing = false;
                continue;

            case '1': {
                for (auto &pair : users) {
                    if (pair.second.getUsername() != currentUser.getUsername()) {
                        filteredUsers.push_back(&pair.second);
                    }
                }
                break;
            }

            case '2': {
                string searchName;
                cout << "Enter name to search (partial, case-insensitive): ";
                getline(cin, searchName);

                if (searchName.empty()) {
                    cout << "Search cancelled.\n";
                    continue;
                }

                string lowerSearch = searchName;
                transform(lowerSearch.begin(), lowerSearch.end(),
                          lowerSearch.begin(), ::tolower);

                for (auto &pair : users) {
                    if (pair.second.getUsername() == currentUser.getUsername())
                        continue;

                    string lowerName = pair.second.getName();
                    transform(lowerName.begin(), lowerName.end(),
                              lowerName.begin(), ::tolower);

                    if (lowerName.find(lowerSearch) != string::npos) {
                        filteredUsers.push_back(&pair.second);
                    }
                }

                if (filteredUsers.empty()) {
                    cout << "No users matched your search.\n";
                    continue;
                }
                break;
            }

            default:
                cout << "Invalid choice.\n";
                continue;
        }

        if (filteredUsers.empty()) continue;

        int currentPage = 0;
        int totalPages =
            (filteredUsers.size() + PAGE_SIZE - 1) / PAGE_SIZE;

        while (true) {
            int start = currentPage * PAGE_SIZE;
            int end = min(start + PAGE_SIZE,
                          (int)filteredUsers.size());

            cout << "\n=== Users (Page "
                 << currentPage + 1 << "/" << totalPages << ") ===\n";

            for (int i = start; i < end; ++i) {
                cout << (i - start + 1) << ". "
                     << filteredUsers[i]->getUsername()
                     << " (" << filteredUsers[i]->getName() << ")\n";
            }

            cout << "\nOptions: n-next, p-prev, 0-back\n";
            cout << "Choose a user number: ";

            string input;
            getline(cin, input);

            if (input == "0") break;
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

            int userChoice;
            try {
                userChoice = stoi(input);
            } catch (...) {
                cout << "Invalid input.\n";
                continue;
            }

            int index = start + userChoice - 1;
            if (userChoice < 1 || index >= end) {
                cout << "Invalid choice.\n";
                continue;
            }

            user *selectedUser = filteredUsers[index];

            cout << "\n=== User Profile ===\n";
            cout << "Username: " << selectedUser->getUsername() << '\n';
            cout << "Name: " << selectedUser->getName() << '\n';
            cout << "Description: "
                 << selectedUser->getDescription() << "\n\n";

            cout << "Options:\n";
            cout << "1. Add as personal connection\n";
            cout << "2. Send private message\n";
            cout << "0. Back\n";
            cout << "Choose an option: ";

            char action;
            cin >> action;
            cin.ignore();

            if (action == '0') continue;

            if (action == '1') {
                if (find(currentUser.getConnections().begin(),
                         currentUser.getConnections().end(),
                         selectedUser->getUsername())
                    != currentUser.getConnections().end()) {
                    cout << "You are already connected with this user.\n";
                } else {
                    currentUser.addConnections(selectedUser->getUsername());
                    cout << "Added successfully!\n";
                }
            } else if (action == '2') {
                browseSendMessage(currentUser.getUsername(),
                                  {selectedUser->getUsername()});
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
}


void messagingModule::run(user &currentUser, unordered_map<string, user> &users) {
    char choice;
    bool loggedIn = true;

    do {
        loadMessages();
        loadAnnouncements();
        cout << "\n=== User Module ===\n";
        cout << "Welcome, " << currentUser.getName() << "! Choose an option:\n";
        cout << "1. Compose Message\n";
        cout << "2. Inbox\n";
        cout << "3. Sent\n";
        cout << "4. View Announcements\n";
        cout << "5. Modify Personal Contents\n";
        cout << "6. Modify Account Security\n";
        cout << "7. Modify Personal Connections\n";
        cout << "8. Browse Users\n";
        cout << "9. Log Out\n";
        cout << "Enter your choice (1-9): ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case '1': {
                bool messaging = true;
                char inChoice;
                while (messaging) {
                    cout << "\n=== Messaging Menu ===\n";
                    cout << "1. Send Private Message\n";
                    cout << "2. Send Group Message\n";
                    cout << "3. Send Announcement\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Choose an option: ";
                    cin >> inChoice;
                    cin.ignore();
                    switch (inChoice) {
                        case '1':
                            sendMessage(currentUser, users, "private");
                            break;
                        case '2':
                            sendMessage(currentUser, users, "group");
                            break;
                        case '3':
                            announceMessage(currentUser);
                            break;
                        case '0':
                            messaging = false;
                            break;
                        default:
                            cout << "Invalid choice. Please enter 0-3.\n";
                            break;
                    }
                }
            }
            break;
            case '2': {
                bool inboxMenu = true;
                char inboxChoice;

                while (inboxMenu) {
                    cout << "\n=== Inbox Menu ===\n";
                    cout << "1. View Private Messages\n";
                    cout << "2. View Group Messages\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Choose an option: ";

                    cin >> inboxChoice;
                    cin.ignore();

                    switch (inboxChoice) {
                        case '1':
                            viewPrivateInbox(currentUser);
                            break;
                        case '2':
                            viewGroupInbox(currentUser);
                            break;
                        case '0':
                            inboxMenu = false;
                            break;
                        default:
                            cout << "Invalid choice. Please enter 0–2.\n";
                            break;
                    }
                }
                break;
            }
            case '3':{
                bool viewing = true;
                char inChoice;
                while (viewing) {
                    cout << "\n=== Sent Messages Menu ===\n";
                    cout << "1. View Sent Private Message\n";
                    cout << "2. View Sent Group Message\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Choose an option: ";
                    cin >> inChoice;
                    cin.ignore();
                    switch (inChoice) {
                        case '1':
                            viewSentPrivate(currentUser);
                            break;
                        case '2':
                            viewSentGroup(currentUser);
                            break;
                        case '0':
                            viewing = false;
                            break;
                        default:
                            cout << "Invalid choice. Please enter 0-2.\n";
                            break;
                    }
                }
            }
                break;
            case '4':
                viewAnnouncements(currentUser);
                break;
            case '5':

                modifyPersonalContents(currentUser);
                break;
            case '6':
                modifyAccountSecurity(currentUser);
                break;
            case '7':
                modifyPersonalConnections(currentUser,users);
                break;
            case '8':
                browseUsers(currentUser,users);
                break;
            case '9':
                loggedIn = false;
                break;
            default:
                cout << "Invalid choice. Please enter a number from 1 to 9.\n";
                break;
        }
    } while (loggedIn);
}
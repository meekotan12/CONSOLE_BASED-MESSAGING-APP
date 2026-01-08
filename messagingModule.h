

#ifndef TEMPOPROJ_MESSAGINGMODULE_H
#define TEMPOPROJ_MESSAGINGMODULE_H

#include <unordered_map>
#include <string>
#include "user.h"
#include<vector>
#include "message.h"


class messagingModule{
public:
    messagingModule() {

    }
    static void run(user &currentUser, std::unordered_map<std::string, user> &users);

    static std::vector<message> allMessages;

    static std::vector<message> allAnnouncements;

    static void announceMessage(user &currentUser);

    static void loadAnnouncements();

    static void loadMessages();

    static void sendMessage(user &currentUser, std::unordered_map<std::string, user> &users, std::string id);

    void announceMessage();

    std::string messageToFile();

    static void viewPrivateInbox(user &currentUser);

    static void reply(std::string sender, std::vector<std::string> recipients,bool b);

    static void viewGroupInbox(user &currentUser);

    static void viewSentPrivate(user &currentUser);

    static void viewSentGroup(user &currentUser);

    static void viewAnnouncements(user &currentUser);

    static void replyToAnnouncement(std::string sender, std::string repTo);

    static void modifyPersonalContents(user &currentUser);

    static void modifyAccountSecurity(user &currentUser);

    static void modifyPersonalConnections(user &currentUser, std::unordered_map<std::string, user> &users);

    static void browseSendMessage(std::string sender, std::vector<std::string> rec);

    static void browseUsers(user &currentUser,std:: unordered_map<std::string, user> &users) ;


private:


};





#endif
#include <iostream>
#include <fstream>
#include "message.h"
#include "validation.h"

using namespace std;

void message::setRecipients(vector<string> rec) {
    recipients = rec;
}

vector <string> message::getRecipients() {
    return recipients;
}

void message::setBody(string mess) {
    body = mess;
}

string message::getBody() {
    return body;
}

string vectorToString(vector<string> v) {
    string vectorString;
    for (int i = 0; i < v.size(); i++) {
        vectorString +=v[i] + ',';
    }
    return vectorString;
}


string message::messageToFile() {
    return sender + "|" + vectorToString(recipients) + "|" + body+ "|" + boolToString(isPrivate) + "|";
}

std::string message::announcementToFile() {
    return sender + "|" + repliedTo + "|" + body + "|";
}


void message::setIsPrivate(bool b) {
    isPrivate = b;
}

bool message::getIsPrivate() {
    return isPrivate;
}

void message::setSender(std::string sndr) {
    sender = sndr;
}

std::string message::getSender() {
    return sender;
}

void message::printMessage() {
    cout<<getSender()<<endl;
    for (auto it: getRecipients()) {
        cout<<it;
    }
    cout<<getBody()<<endl;
}

void message::setRepliedTo(std::string snippet) {
    repliedTo = snippet;
}

string message::getRepliedTo() {
    return repliedTo;
}





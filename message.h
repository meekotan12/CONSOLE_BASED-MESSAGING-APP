
#ifndef TEMPOPROJ_MESSAGE_H
#define TEMPOPROJ_MESSAGE_H
#include <string>
#include <vector>

class message {
    public:
    message(std::string sndr,std::vector<std::string> rec, std::string mess) {
        sender = sndr;
        recipients=rec;
        body=mess;
        isPrivate=false;
    }

    message(std::string sndr,std::string mess) {
        sender = sndr;
        body = mess;
    }

    void setRecipients(std::vector<std::string> rec);

    std::vector <std::string> getRecipients();

    void setBody(std::string mess);

    std::string getBody();

    std::string messageToFile();

    std::string announcementToFile();

    void setIsPrivate(bool b);

    bool getIsPrivate();

    void setSender(std::string sndr);

    std::string getSender();

    void printMessage();

    void setRepliedTo(std::string snippet);

    std::string getRepliedTo();


    private:
    std::vector<std::string> recipients;
    std::string body;
    std::string sender;
    std::string repliedTo;
    bool isPrivate;


};


#endif //TEMPOPROJ_MESSAGE_H
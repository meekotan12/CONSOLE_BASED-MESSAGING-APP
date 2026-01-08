


#ifndef TEMPOPROJ_USER_H
#define TEMPOPROJ_USER_H
#include <iostream>
#include <vector>
class user{
public:


    user(std::string n, std::string un, std::string p, std::string q, std::string a, bool req, bool app) {
        name = n;
        username = un;
        password = p;
        secQ = q;
        secA = a;
        description = "Default User";
        changePassRequest = req;
        changePassApproval = app;
        isLocked = false;
    }

    std::string userToFile();

    std::string printUser();

    std::string connsToString();

    void addConnections(std::string str);

    std::string getPassword();

    void setPassword(std::string p);

    void setDescription(std::string desc);

    std::string getDescription();

    std::string getSecQ();

    std::string getSecA();

    void setChangePassRequest(bool req);

    bool getChangePassRequest();

    void setChangePassApproval(bool app);

    bool getChangePassApproval();

    void setName(std::string n);

    void setSecA(std::string ans);

    std::string getName();

    std::string getUsername();

    std::vector<std::string> &getConnections();

    void setIsLocked(bool isLocked);

    bool getIsLocked();

    void setUsername(std::string u);





private:
    std::string name;
    std::string username;
    std::string password;
    std::string secQ;
    std::string secA;
    std::string description;
    std::vector<std::string> connections;
    bool isLocked;
    bool changePassRequest;
    bool changePassApproval;
};



#endif //TEMPOPROJ_USER_H
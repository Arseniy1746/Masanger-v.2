#pragma once
#include <string>

class User {
private:
    std::string User_Name;
    std::string Password;
    int ID;

public:
    User(std::string user_name, std::string password, int id);
    ~User();

    void SetName(std::string NewName);
    std::string GetName() const;
    std::string GetPassword() const;
    int GetID() const;
};

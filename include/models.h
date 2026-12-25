#pragma once
#include <string>

struct Transaction {
    std::string category;
    std::string name;
    double amount = 0.0;
    std::string date;
};

class User {
private:
    std::string username;
    std::string password;
    std::string trname;

public:
    void setUsername(const std::string& uname) { username = uname; }
    void setPassword(const std::string& pword) { password = pword; }
    void setTrname(const std::string& tname) { trname = tname; }
    const std::string& getUsername() const { return username; }
    const std::string& getPassword() const { return password; }
    const std::string& getTrname() const { return trname; }
};

class Node {
private:
    std::string hashedpassword;

public:
    void setHashedPassword(const std::string& password) { hashedpassword = password; }
    std::string getHashedPassword() const { return hashedpassword; }
    void hash(std::string& password);
};

bool registerUser(
    const std::string& username,
    const std::string& password,
    const std::string& confirmPassword,
    User& user,
    std::string& errorMessage
);

bool loginUser(
    const std::string& username,
    const std::string& password,
    User& user,
    std::string& errorMessage
);

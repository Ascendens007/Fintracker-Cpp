#include "models.h"
#include <cctype>
#include <fstream>
#include <string>

namespace {

std::string trimCopy(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

bool containsWhitespace(const std::string& input) {
    for (char ch : input) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            return true;
        }
    }
    return false;
}

void stripCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

bool usernameExists(const std::string& username, bool& fileExists) {
    std::ifstream file("usernames.txt");
    if (!file.is_open()) {
        fileExists = false;
        return false;
    }
    fileExists = true;

    std::string line;
    while (std::getline(file, line)) {
        stripCarriageReturn(line);
        if (line == username) {
            return true;
        }
    }
    return false;
}

}

bool registerUser(
    const std::string& username,
    const std::string& password,
    const std::string& confirmPassword,
    User& user,
    std::string& errorMessage
) {
    std::string cleanUsername = trimCopy(username);
    if (cleanUsername.empty()) {
        errorMessage = "Username cannot be empty.";
        return false;
    }
    if (containsWhitespace(cleanUsername)) {
        errorMessage = "Username cannot contain spaces.";
        return false;
    }
    if (password.empty()) {
        errorMessage = "Password cannot be empty.";
        return false;
    }
    if (password != confirmPassword) {
        errorMessage = "Passwords do not match.";
        return false;
    }

    bool fileExists = false;
    if (usernameExists(cleanUsername, fileExists)) {
        errorMessage = "That username already exists.";
        return false;
    }

    std::string hashed = password;
    Node passwordNode;
    passwordNode.hash(hashed);

    std::ofstream usernamesFile("usernames.txt", std::ios::app);
    if (!usernamesFile.is_open()) {
        errorMessage = "Failed to open usernames.txt for writing.";
        return false;
    }
    usernamesFile << cleanUsername << '\n';
    usernamesFile.close();

    std::string storedEntry = cleanUsername + ' ' + hashed;
    std::ofstream passwordsFile("passwords.txt", std::ios::app);
    if (!passwordsFile.is_open()) {
        errorMessage = "Failed to open passwords.txt for writing.";
        return false;
    }
    passwordsFile << storedEntry << '\n';
    passwordsFile.close();

    user.setUsername(cleanUsername);
    user.setPassword(storedEntry);
    user.setTrname(cleanUsername + "_transactions.txt");
    errorMessage.clear();
    return true;
}

bool loginUser(
    const std::string& username,
    const std::string& password,
    User& user,
    std::string& errorMessage
) {
    std::string cleanUsername = trimCopy(username);
    if (cleanUsername.empty() || password.empty()) {
        errorMessage = "Please enter both username and password.";
        return false;
    }

    bool fileExists = false;
    bool exists = usernameExists(cleanUsername, fileExists);
    if (!fileExists) {
        errorMessage = "No accounts exist yet. Please sign up first.";
        return false;
    }
    if (!exists) {
        errorMessage = "That username does not exist.";
        return false;
    }

    std::string hashed = password;
    Node passwordNode;
    passwordNode.hash(hashed);
    std::string expectedEntry = cleanUsername + ' ' + hashed;

    std::ifstream passwordsFile("passwords.txt");
    if (!passwordsFile.is_open()) {
        errorMessage = "Failed to open passwords.txt.";
        return false;
    }

    bool matched = false;
    std::string line;
    while (std::getline(passwordsFile, line)) {
        stripCarriageReturn(line);
        if (line == expectedEntry) {
            matched = true;
            break;
        }
    }

    if (!matched) {
        errorMessage = "That password is incorrect.";
        return false;
    }

    user.setUsername(cleanUsername);
    user.setPassword(expectedEntry);
    user.setTrname(cleanUsername + "_transactions.txt");
    errorMessage.clear();
    return true;
}

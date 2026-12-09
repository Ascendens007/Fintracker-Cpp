#include "models.h"
#include <cmath>
#include <fstream>

void Node::hash(std::string& password) {
    double sum = 0;
    for(int i = 0; i < password.length(); i++) {
        double temp = (i + 1) * password[i] * 0.6180339887498949;
        sum += temp - std::floor(temp);
    }
    password = std::to_string(static_cast<long long>(sum * 1000000));
}



bool Node::search(const std::string& password) {
    Node newNode;
    std::string hashedPassword = password;
    newNode.hash(hashedPassword);

    std::fstream file;
    file.open("passwords.txt", std::ios::in);

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (line == hashedPassword) {
                file.close();
                return true;
            }
        }
        file.close();
    }
    return false;
}
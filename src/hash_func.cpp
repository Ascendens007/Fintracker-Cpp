#include "models.h"
#include <cmath>
#include <cstddef>

void Node::hash(std::string& password) {
    double sum = 0.0;
    for (std::size_t i = 0; i < password.length(); ++i) {
        double temp = (static_cast<int>(i) + 1) * password[i] * 0.6180339887498949;
        sum += temp - std::floor(temp);
    }
    password = std::to_string(static_cast<long long>(sum * 1000000));
}

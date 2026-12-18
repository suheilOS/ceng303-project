#include "student.h"
#include <algorithm>
#include <cctype>

bool is_valid_id(int id) {
    return id > 0;
}

bool is_non_empty(const std::string& value) {
    return std::any_of(value.begin(), value.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    });
}

bool is_valid_email(const std::string& email) {
    if (!is_non_empty(email)) {
        return false;
    }
    if (email.find(' ') != std::string::npos) {
        return false;
    }
    auto at_pos = email.find('@');
    if (at_pos == std::string::npos || at_pos == 0) {
        return false;
    }
    auto dot_pos = email.find('.', at_pos + 1);
    return dot_pos != std::string::npos && dot_pos > at_pos + 1 && dot_pos + 1 < email.size();
}

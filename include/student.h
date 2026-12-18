#pragma once

#include <string>

struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string dept;
    std::string email;
};

bool is_valid_id(int id);
bool is_non_empty(const std::string& value);
bool is_valid_email(const std::string& email);

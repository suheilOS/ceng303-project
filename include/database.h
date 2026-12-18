#pragma once

#include "student.h"
#include <pqxx/pqxx>
#include <string>
#include <vector>

class Database {
public:
    explicit Database(const std::string& conn_str);

    void ensure_schema();
    void add_student(const Student& student);
    std::vector<Student> list_students();
    bool update_student(const Student& patch);
    bool delete_student(int id);

private:
    pqxx::connection conn_;
};

#include "database.h"
#include <stdexcept>

Database::Database(const std::string& conn_str) : conn_(conn_str) {
    if (!conn_.is_open()) {
        throw std::runtime_error("Failed to open PostgreSQL connection.");
    }
}

void Database::ensure_schema() {
    pqxx::work txn(conn_);
    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "surname TEXT NOT NULL, "
        "dept TEXT NOT NULL, "
        "email TEXT NOT NULL UNIQUE"
        ");"
    );
    txn.commit();
}

void Database::add_student(const Student& student) {
    try {
        pqxx::work txn(conn_);
        txn.exec_params(
            "INSERT INTO students (id, name, surname, dept, email) VALUES ($1, $2, $3, $4, $5);",
            student.id, student.name, student.surname, student.dept, student.email
        );
        txn.commit();
    } catch (const pqxx::unique_violation&) {
        throw std::runtime_error("Student with this ID or email already exists.");
    }
}

std::vector<Student> Database::list_students() {
    pqxx::read_transaction txn(conn_);
    pqxx::result res = txn.exec(
        "SELECT id, name, surname, dept, email FROM students ORDER BY id ASC;"
    );

    std::vector<Student> students;
    students.reserve(res.size());
    for (const auto& row : res) {
        students.push_back({
            row[0].as<int>(),
            row[1].as<std::string>(),
            row[2].as<std::string>(),
            row[3].as<std::string>(),
            row[4].as<std::string>()
        });
    }
    return students;
}

bool Database::update_student(const Student& patch) {
    try {
        pqxx::work txn(conn_);
        pqxx::result res = txn.exec_params(
            "UPDATE students SET "
            "name = COALESCE(NULLIF($2, ''), name), "
            "surname = COALESCE(NULLIF($3, ''), surname), "
            "dept = COALESCE(NULLIF($4, ''), dept), "
            "email = COALESCE(NULLIF($5, ''), email) "
            "WHERE id = $1;",
            patch.id, patch.name, patch.surname, patch.dept, patch.email
        );
        txn.commit();
        return res.affected_rows() > 0;
    } catch (const pqxx::unique_violation&) {
        throw std::runtime_error("Another student already uses that email.");
    }
}

bool Database::delete_student(int id) {
    pqxx::work txn(conn_);
    pqxx::result res = txn.exec_params("DELETE FROM students WHERE id = $1;", id);
    txn.commit();
    return res.affected_rows() > 0;
}

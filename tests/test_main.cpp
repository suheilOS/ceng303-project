#include "database.h"
#include "logger.h"
#include "student.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

static void require(bool cond, const std::string& msg) {
    if (!cond) {
        throw std::runtime_error("Assertion failed: " + msg);
    }
}

static std::string get_env_or(const char* name, const std::string& fallback) {
    const char* val = std::getenv(name);
    return val ? std::string(val) : fallback;
}

static std::string make_conn_str() {
    return "host=" + get_env_or("POSTGRES_HOST", "sis-postgres") +
           " port=" + get_env_or("POSTGRES_PORT", "5432") +
           " dbname=" + get_env_or("POSTGRES_DB", "sis_db") +
           " user=" + get_env_or("POSTGRES_USER", "sis_user") +
           " password=" + get_env_or("POSTGRES_PASSWORD", "changeme");
}

static void test_valid_id() {
    require(is_valid_id(1), "1 should be valid");
    require(is_valid_id(1001), "1001 should be valid");
    require(!is_valid_id(0), "0 should be invalid");
    require(!is_valid_id(-5), "-5 should be invalid");
}

static void test_non_empty() {
    require(is_non_empty("Ali"), "Ali should be non-empty");
    require(is_non_empty("  CSE  "), "padded text should be non-empty");
    require(!is_non_empty(""), "empty string should fail");
    require(!is_non_empty("   \t\n"), "whitespace should fail");
}

static void test_valid_email() {
    require(is_valid_email("ali@school.edu"), "valid school email");
    require(!is_valid_email(""), "empty email should fail");
    require(!is_valid_email("alischool.edu"), "missing @ should fail");
    require(!is_valid_email("ali@school"), "missing domain dot should fail");
    require(!is_valid_email("ali @school.edu"), "space in email should fail");
}

static void test_logger_writes_file() {
    std::string path = "/tmp/sis_test_log.log";
    std::filesystem::remove(path);

    Logger logger(path);
    logger.info("hello info");
    logger.error("hello error");

    std::ifstream in(path);
    require(in.is_open(), "log file should be created");
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    require(content.find("[INFO] hello info") != std::string::npos, "missing INFO entry");
    require(content.find("[ERROR] hello error") != std::string::npos, "missing ERROR entry");
    std::filesystem::remove(path);
}

static void test_db_ensure_schema() {
    Database db(make_conn_str());
    db.ensure_schema();
    db.ensure_schema();  // Idempotent second call
}

static void test_db_add_and_list() {
    Database db(make_conn_str());
    db.ensure_schema();
    db.delete_student(9001);

    db.add_student({9001, "Test", "Student", "CSE", "test9001@school.edu"});
    auto list = db.list_students();
    bool found = false;
    for (const auto& s : list) {
        if (s.id == 9001 && s.email == "test9001@school.edu") {
            found = true;
        }
    }
    require(found, "added student 9001 should appear in list");
    db.delete_student(9001);
}

static void test_db_duplicate_rejected() {
    Database db(make_conn_str());
    db.ensure_schema();
    db.delete_student(9002);

    db.add_student({9002, "Dup", "User", "EEE", "dup9002@school.edu"});
    bool threw = false;
    try {
        db.add_student({9002, "Dup", "User", "EEE", "dup9002@school.edu"});
    } catch (const std::runtime_error&) {
        threw = true;
    }
    db.delete_student(9002);
    require(threw, "duplicate student ID should throw");
}

static void test_db_update_student() {
    Database db(make_conn_str());
    db.ensure_schema();
    db.delete_student(9003);

    db.add_student({9003, "Old", "Name", "ME", "old9003@school.edu"});
    require(db.update_student({9003, "", "", "CSE", "new9003@school.edu"}), "existing update should return true");
    require(!db.update_student({999999, "Ghost", "", "", ""}), "missing update should return false");

    bool updated = false;
    for (const auto& s : db.list_students()) {
        if (s.id == 9003 && s.name == "Old" && s.dept == "CSE" && s.email == "new9003@school.edu") {
            updated = true;
        }
    }
    db.delete_student(9003);
    require(updated, "updated fields should persist and untouched fields remain");
}

static void test_db_delete_student() {
    Database db(make_conn_str());
    db.ensure_schema();
    db.delete_student(9004);

    db.add_student({9004, "Del", "User", "CE", "del9004@school.edu"});
    require(db.delete_student(9004), "deleting existing student should return true");
    require(!db.delete_student(9004), "deleting missing student should return false");
}

static void test_cli_exit_codes() {
    int help_rc = std::system("sis --help >/dev/null 2>&1");
    require(help_rc == 0, "sis --help should exit 0");

    int bad_rc = std::system("sis unknown_cmd >/dev/null 2>&1");
    require(bad_rc != 0, "sis unknown_cmd should exit non-zero");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: sis_tests <test_name>\n";
        return 1;
    }

    const std::string name = argv[1];
    try {
        if (name == "valid_id") test_valid_id();
        else if (name == "non_empty") test_non_empty();
        else if (name == "valid_email") test_valid_email();
        else if (name == "logger") test_logger_writes_file();
        else if (name == "db_schema") test_db_ensure_schema();
        else if (name == "db_add_list") test_db_add_and_list();
        else if (name == "db_duplicate") test_db_duplicate_rejected();
        else if (name == "db_update") test_db_update_student();
        else if (name == "db_delete") test_db_delete_student();
        else if (name == "cli_exit_codes") test_cli_exit_codes();
        else {
            std::cerr << "Unknown test: " << name << "\n";
            return 1;
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAILED [" << name << "]: " << e.what() << "\n";
        return 1;
    }
}

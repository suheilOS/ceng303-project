#include "database.h"
#include "logger.h"
#include "student.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

static std::string get_env_or(const char* name, const std::string& fallback) {
    const char* val = std::getenv(name);
    return val ? std::string(val) : fallback;
}

static void print_usage() {
    std::cout
        << "Usage:\n"
        << "  sis add --id <int> --name <str> --surname <str> --dept <str> --email <str>\n"
        << "  sis list\n"
        << "  sis update --id <int> [--name <str>] [--surname <str>] [--dept <str>] [--email <str>]\n"
        << "  sis delete --id <int>\n";
}

static int parse_id(const std::string& raw) {
    if (raw.empty()) {
        throw std::invalid_argument("Missing required --id.");
    }
    try {
        std::size_t pos = 0;
        int id = std::stoi(raw, &pos);
        if (pos != raw.size() || !is_valid_id(id)) {
            throw std::invalid_argument("Invalid --id.");
        }
        return id;
    } catch (const std::exception&) {
        throw std::invalid_argument("Invalid --id value: '" + raw + "'. Must be a positive integer.");
    }
}

static Student parse_student_flags(int argc, char* argv[]) {
    Student s;
    std::string raw_id;

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        auto next_val = [&]() -> std::string {
            if (i + 1 >= argc) throw std::invalid_argument("Missing value for " + arg);
            return argv[++i];
        };

        if (arg == "--id") raw_id = next_val();
        else if (arg == "--name") s.name = next_val();
        else if (arg == "--surname") s.surname = next_val();
        else if (arg == "--dept") s.dept = next_val();
        else if (arg == "--email") s.email = next_val();
        else throw std::invalid_argument("Unknown option: " + arg);
    }

    s.id = parse_id(raw_id);
    return s;
}

static void print_students(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(16) << "NAME"
              << std::setw(16) << "SURNAME"
              << std::setw(10) << "DEPT"
              << "EMAIL\n";
    for (const auto& s : students) {
        std::cout << std::left
                  << std::setw(8) << s.id
                  << std::setw(16) << s.name
                  << std::setw(16) << s.surname
                  << std::setw(10) << s.dept
                  << s.email << "\n";
    }
}

int main(int argc, char* argv[]) {
    Logger logger(get_env_or("SIS_LOG_FILE", "/app/logs/sis.log"));

    if (argc < 2 || std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h") {
        print_usage();
        return argc < 2 ? 1 : 0;
    }

    const std::string command = argv[1];

    // POSTGRES_HOST resolves to the Postgres container via Docker's private network DNS
    const std::string conn_str =
        "host=" + get_env_or("POSTGRES_HOST", "sis-postgres") +
        " port=" + get_env_or("POSTGRES_PORT", "5432") +
        " dbname=" + get_env_or("POSTGRES_DB", "sis_db") +
        " user=" + get_env_or("POSTGRES_USER", "sis_user") +
        " password=" + get_env_or("POSTGRES_PASSWORD", "changeme");

    try {
        Database db(conn_str);
        db.ensure_schema();

        if (command == "list") {
            auto students = db.list_students();
            logger.info("Listed " + std::to_string(students.size()) + " student(s).");
            print_students(students);
            return 0;
        }

        Student s = parse_student_flags(argc, argv);

        if (command == "add") {
            if (!is_non_empty(s.name)) throw std::invalid_argument("Missing or empty --name.");
            if (!is_non_empty(s.surname)) throw std::invalid_argument("Missing or empty --surname.");
            if (!is_non_empty(s.dept)) throw std::invalid_argument("Missing or empty --dept.");
            if (!is_valid_email(s.email)) throw std::invalid_argument("Invalid --email address.");

            db.add_student(s);
            logger.info("Added student id=" + std::to_string(s.id));
            std::cout << "Student " << s.id << " added successfully.\n";
        } else if (command == "update") {
            if (s.name.empty() && s.surname.empty() && s.dept.empty() && s.email.empty()) {
                throw std::invalid_argument("Provide at least one field to update.");
            }
            if (!s.email.empty() && !is_valid_email(s.email)) {
                throw std::invalid_argument("Invalid --email address.");
            }
            if (!db.update_student(s)) {
                throw std::runtime_error("Student " + std::to_string(s.id) + " not found.");
            }
            logger.info("Updated student id=" + std::to_string(s.id));
            std::cout << "Student " << s.id << " updated successfully.\n";
        } else if (command == "delete") {
            if (!db.delete_student(s.id)) {
                throw std::runtime_error("Student " + std::to_string(s.id) + " not found.");
            }
            logger.info("Deleted student id=" + std::to_string(s.id));
            std::cout << "Student " << s.id << " deleted successfully.\n";
        } else {
            throw std::invalid_argument("Unknown command: " + command);
        }
        return 0;
    } catch (const std::exception& e) {
        logger.error(e.what());
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}

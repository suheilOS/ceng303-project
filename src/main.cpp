#include <cstdlib>
#include <iostream>
#include <pqxx/pqxx>
#include <string>

static std::string get_env_or(const char* name, const std::string& fallback) {
    const char* val = std::getenv(name);
    return val ? std::string(val) : fallback;
}

int main() {
    // POSTGRES_HOST resolves to the Postgres container via Docker's private network DNS
    std::string host = get_env_or("POSTGRES_HOST", "sis-postgres");
    std::string port = get_env_or("POSTGRES_PORT", "5432");
    std::string db   = get_env_or("POSTGRES_DB", "sis_db");
    std::string user = get_env_or("POSTGRES_USER", "sis_user");
    std::string pass = get_env_or("POSTGRES_PASSWORD", "changeme");

    std::string conn_str =
        "host=" + host +
        " port=" + port +
        " dbname=" + db +
        " user=" + user +
        " password=" + pass;

    try {
        pqxx::connection conn(conn_str);
        if (conn.is_open()) {
            std::cout << "Connected to PostgreSQL (" << conn.dbname() << ")." << std::endl;
            return 0;
        }
        std::cerr << "Failed to open PostgreSQL connection." << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Database error: " << e.what() << std::endl;
        return 1;
    }
}

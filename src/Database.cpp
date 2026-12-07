#include "Database.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {
std::string getEnvOrDefault(const char* key, const std::string& fallback) {
	const char* val = std::getenv(key);
	return (val != nullptr && val[0] != '\0') ? std::string(val) : fallback;
}
} //namespace


Database::Database() {
	std::string connStr = buildConnectionString();
	conn_ = std::make_unique<pqxx::connection>(connStr);
	if (!conn_->is_open()) {
		throw std::runtime_error("Failed to open PostgreSQL connection.");
	}
}

std::string Database::buildConnectionString() const {
    std::string host = getEnvOrDefault("DB_HOST", "localhost");
    std::string port = getEnvOrDefault("DB_PORT", "5432");
    std::string dbName = getEnvOrDefault("POSTGRES_DB", "sis_db");
    std::string user = getEnvOrDefault("POSTGRES_USER", "sis_user");
    std::string password = getEnvOrDefault("POSTGRES_PASSWORD", "sis_pass");

    return "host=" + host +
           " port=" + port +
           " dbname=" + dbName +
           " user=" + user +
           " password=" + password;
}
bool Database::isConnected() const {
    return conn_ && conn_->is_open();
}

pqxx::connection& Database::getConnection() {
    if (!isConnected()) {
        throw std::runtime_error("Database connection is not active.");
    }
    return *conn_;
}

void Database::initializeSchema() {
    pqxx::work txn(getConnection());
    txn.exec(R"(
        CREATE TABLE IF NOT EXISTS students (
            id SERIAL PRIMARY KEY,
            student_number VARCHAR(20) UNIQUE NOT NULL,
            first_name VARCHAR(100) NOT NULL,
            last_name VARCHAR(100) NOT NULL,
            department VARCHAR(100) NOT NULL,
            email VARCHAR(150) UNIQUE NOT NULL,
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
        );
    )");
    txn.commit();
}

#include "Database.hpp"
#include <iostream>
#include <exception>

int main() {
    try {
        std::cout << "[INFO] Connecting to PostgreSQL database..." << std::endl;
        Database db;

        if (db.isConnected()) {
            std::cout << "[OK] Connected to database successfully." << std::endl;
        }

        std::cout << "[INFO] Initializing database schema..." << std::endl;
        db.initializeSchema();
        std::cout << "[OK] Schema initialized (students table ready)." << std::endl;

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] Database initialization failed: " << e.what() << std::endl;
        return 1;
    }
}

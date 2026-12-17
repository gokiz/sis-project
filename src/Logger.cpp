#include "Logger.hpp"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

void Logger::info(const std::string& message) { write("INFO", message); }
void Logger::error(const std::string& message) { write("ERROR", message); }

void Logger::write(const std::string& level, const std::string& message) {
    std::time_t now = std::time(nullptr);
    std::ostringstream line;
    line << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S")
         << " [" << level << "] " << message;

    (level == "ERROR" ? std::cerr : std::cout) << line.str() << '\n';

    const char* path = std::getenv("LOG_FILE");
    std::ofstream file(path ? path : "sis.log", std::ios::app);
    if (file) {
        file << line.str() << '\n';
    }
}

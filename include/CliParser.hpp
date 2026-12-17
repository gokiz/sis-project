#ifndef CLI_PARSER_HPP
#define CLI_PARSER_HPP

#include <stdexcept>
#include <string>

class CliArgumentError : public std::runtime_error {
public:
    explicit CliArgumentError(const std::string& message)
        : std::runtime_error(message) {}
};

struct CliOptions {
    bool showHelp = false;
    bool showVersion = false;
    std::string dbHost;
    int dbPort = 0; // 0 means use env/default
};

class CliParser {
public:
    static CliOptions parse(int argc, char* argv[]);
    static void printHelp(const char* programName);
};

#endif // CLI_PARSER_HPP

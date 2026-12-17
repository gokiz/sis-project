#ifndef CLI_PARSER_HPP
#define CLI_PARSER_HPP

#include <map>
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
    std::string command; // empty means interactive menu
    std::map<std::string, std::string> fields;
};

class CliParser {
public:
    static CliOptions parse(int argc, char* argv[]);
    static void printHelp(const char* programName);

private:
    static void validateCommand(const CliOptions& opts);
};

#endif // CLI_PARSER_HPP

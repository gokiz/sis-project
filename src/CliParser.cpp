#include "CliParser.hpp"
#include <iostream>
#include <string>

void CliParser::printHelp(const char* programName) {
    std::cout << "Usage: " << programName << " [OPTIONS]\n\n"
              << "Options:\n"
              << "  -h, --help            Show this help message and exit\n"
              << "  -v, --version         Show version information and exit\n"
              << "      --host <hostname> Override DB_HOST environment variable\n"
              << "      --port <number>   Override DB_PORT environment variable (1-65535)\n";
}

CliOptions CliParser::parse(int argc, char* argv[]) {
    CliOptions opts;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            opts.showHelp = true;
            return opts;
        } else if (arg == "-v" || arg == "--version") {
            opts.showVersion = true;
            return opts;
        } else if (arg == "--host") {
            if (i + 1 >= argc) {
                throw CliArgumentError("Missing value for '--host'.");
            }
            std::string host = argv[++i];
            if (host.empty() || host.rfind("-", 0) == 0) {
                throw CliArgumentError("Invalid hostname for '--host': " + host);
            }
            opts.dbHost = host;
        } else if (arg == "--port") {
            if (i + 1 >= argc) {
                throw CliArgumentError("Missing value for '--port'.");
            }
            std::string portStr = argv[++i];
            try {
                size_t idx = 0;
                int port = std::stoi(portStr, &idx);
                if (idx != portStr.size() || port < 1 || port > 65535) {
                    throw CliArgumentError("Port must be an integer between 1 and 65535: " + portStr);
                }
                opts.dbPort = port;
            } catch (const std::invalid_argument&) {
                throw CliArgumentError("Port must be numeric: " + portStr);
            } catch (const std::out_of_range&) {
                throw CliArgumentError("Port number out of range: " + portStr);
            }
        } else {
            throw CliArgumentError("Unknown CLI argument: " + arg + " (use --help for usage)");
        }
    }

    return opts;
}

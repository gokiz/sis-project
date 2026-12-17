#include "CliParser.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {
// Builds an argv array from strings and runs the parser
CliOptions parse(std::vector<std::string> args) {
    args.insert(args.begin(), "sis");
    std::vector<char*> argv;
    for (auto& a : args) {
        argv.push_back(&a[0]);
    }
    return CliParser::parse(static_cast<int>(argv.size()), argv.data());
}

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (!ok) {
        std::exit(1);
    }
}

bool rejected(const std::vector<std::string>& args) {
    try {
        parse(args);
    } catch (const CliArgumentError&) {
        return true;
    }
    return false;
}
} // namespace

int main() {
    check(parse({"list"}).command == "list", "list command parsed");
    check(parse({"delete", "--id", "1001"}).fields["id"] == "1001", "delete id parsed");
    check(rejected({"add", "--id", "1001"}), "add with missing fields rejected");
    check(rejected({"update", "--id", "1001"}), "update without changes rejected");
    check(rejected({"--port", "70000"}), "port out of range rejected");
    return 0;
}

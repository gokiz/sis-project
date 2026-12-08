#include "StudentValidator.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>

template <typename Func>
void expectInvalidArgument(Func fn, const std::string& caseName) {
    try {
        fn();
        std::cerr << "[FAIL] Expected invalid_argument for: " << caseName << "\n";
        std::exit(1);
    } catch (const std::invalid_argument&) {
        std::cout << "[PASS] " << caseName << "\n";
    }
}

int main() {
    Student valid{0, "2026001", "Gokcen", "Ozturk", "Computer Engineering", "gokcen@example.com", ""};
    StudentValidator::validateStudent(valid);
    std::cout << "[PASS] Valid student record accepted\n";

    expectInvalidArgument([]() {
        Student s{0, "", "Gokcen", "Ozturk", "CENG", "gokcen@example.com", ""};
        StudentValidator::validateStudent(s);
    }, "Empty student number rejected");

    expectInvalidArgument([]() {
        Student s{0, "2026001", "   ", "Ozturk", "CENG", "gokcen@example.com", ""};
        StudentValidator::validateStudent(s);
    }, "Whitespace-only first name rejected");

    expectInvalidArgument([]() {
        Student s{0, "2026001", "Gokcen", "Ozturk", "", "gokcen@example.com", ""};
        StudentValidator::validateStudent(s);
    }, "Empty department rejected");

    expectInvalidArgument([]() {
        StudentValidator::validateStudentNumber("2026-001!");
    }, "Non-alphanumeric student number rejected");

    expectInvalidArgument([]() {
        StudentValidator::validateStudentNumber("123456789012345678901");
    }, "Student number greater than 20 chars rejected");

    expectInvalidArgument([]() {
        StudentValidator::validateEmail("not-an-email");
    }, "Email without @ rejected");

    expectInvalidArgument([]() {
        StudentValidator::validateEmail("user@domain");
    }, "Email without TLD rejected");

    std::cout << "[OK] All validation unit tests passed!\n";
    return 0;
}

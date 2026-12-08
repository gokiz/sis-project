#include "StudentValidator.hpp"
#include <algorithm>
#include <cctype>
#include <regex>
#include <stdexcept>

void StudentValidator::validateNonEmpty(const std::string& value, const std::string& fieldName) {
    bool allWhitespace = std::all_of(value.begin(), value.end(), [](unsigned char c) {
        return std::isspace(c);
    });
    if (value.empty() || allWhitespace) {
        throw std::invalid_argument(fieldName + " cannot be empty.");
    }
}

void StudentValidator::validateStudentNumber(const std::string& studentNumber) {
    validateNonEmpty(studentNumber, "Student number");
    if (studentNumber.size() > 20) {
        throw std::invalid_argument("Student number cannot exceed 20 characters.");
    }
    bool validChars = std::all_of(studentNumber.begin(), studentNumber.end(), [](unsigned char c) {
        return std::isalnum(c);
    });
    if (!validChars) {
        throw std::invalid_argument("Student number must be alphanumeric.");
    }
}

void StudentValidator::validateEmail(const std::string& email) {
    validateNonEmpty(email, "Email");
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    if (!std::regex_match(email, pattern)) {
        throw std::invalid_argument("Invalid email format: " + email);
    }
}

void StudentValidator::validateStudent(const Student& student) {
    validateStudentNumber(student.student_number);
    validateNonEmpty(student.first_name, "First name");
    validateNonEmpty(student.last_name, "Last name");
    validateNonEmpty(student.department, "Department");
    validateEmail(student.email);
}

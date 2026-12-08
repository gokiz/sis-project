#ifndef STUDENT_VALIDATOR_HPP
#define STUDENT_VALIDATOR_HPP

#include "StudentRepository.hpp"
#include <string>

class StudentValidator {
public:
	static void validateStudent(const Student& student);
    static void validateStudentNumber(const std::string& studentNumber);
    static void validateEmail(const std::string& email);
    static void validateNonEmpty(const std::string& value, const std::string& fieldName);
};

#endif // STUDENT_VALIDATOR_HPP



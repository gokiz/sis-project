#ifndef STUDENT_REPOSITORY_HPP
#define STUDENT_REPOSITORY_HPP

#include "Database.hpp"
#include <string>
#include <vector>
#include <optional>

struct Student {
    int id = 0;
    std::string student_number;
    std::string first_name;
    std::string last_name;
    std::string department;
    std::string email;
    std::string created_at;
};

class StudentRepository {
public:
    explicit StudentRepository(Database& db);

    // Creates a new student record inside an explicit transaction
    int createStudent(const Student& student);

    // Retrieves all students ordered by id
    std::vector<Student> getAllStudents();

    // Finds a single student by student_number
    std::optional<Student> getStudentByNumber(const std::string& studentNumber);

    // Updates department and email for an existing student_number
    bool updateStudent(const std::string& studentNumber,
                       const std::string& newDepartment,
                       const std::string& newEmail);

    // Deletes a student record by student_number
    bool deleteStudent(const std::string& studentNumber);

private:
    Database& db_;
};

#endif // STUDENT_REPOSITORY_HPP




#include "StudentRepository.hpp"
#include "StudentValidator.hpp"
#include <stdexcept>

StudentRepository::StudentRepository(Database& db) : db_(db) {}

int StudentRepository::createStudent(const Student& student) {
    StudentValidator::validateStudent(student);

    pqxx::work txn(db_.getConnection());
    pqxx::result res = txn.exec_params(
        "INSERT INTO students (student_number, first_name, last_name, department, email) "
        "VALUES ($1, $2, $3, $4, $5) RETURNING id;",
        student.student_number,
        student.first_name,
        student.last_name,
        student.department,
        student.email
    );
    txn.commit();

    if (res.empty()) {
        throw std::runtime_error("Failed to retrieve inserted student ID.");
    }
    return res[0][0].as<int>();
}

std::vector<Student> StudentRepository::getAllStudents() {
    pqxx::read_transaction txn(db_.getConnection());
    pqxx::result res = txn.exec(
        "SELECT id, student_number, first_name, last_name, department, email, created_at::text "
        "FROM students ORDER BY id ASC;"
    );

    std::vector<Student> students;
    students.reserve(res.size());
    for (const auto& row : res) {
        Student s;
        s.id = row["id"].as<int>();
        s.student_number = row["student_number"].as<std::string>();
        s.first_name = row["first_name"].as<std::string>();
        s.last_name = row["last_name"].as<std::string>();
        s.department = row["department"].as<std::string>();
        s.email = row["email"].as<std::string>();
        s.created_at = row["created_at"].as<std::string>();
        students.push_back(std::move(s));
    }
    return students;
}

std::optional<Student> StudentRepository::getStudentByNumber(const std::string& studentNumber) {
    StudentValidator::validateStudentNumber(studentNumber);

    pqxx::read_transaction txn(db_.getConnection());
    pqxx::result res = txn.exec_params(
        "SELECT id, student_number, first_name, last_name, department, email, created_at::text "
        "FROM students WHERE student_number = $1;",
        studentNumber
    );

    if (res.empty()) {
        return std::nullopt;
    }

    const auto& row = res[0];
    Student s;
    s.id = row["id"].as<int>();
    s.student_number = row["student_number"].as<std::string>();
    s.first_name = row["first_name"].as<std::string>();
    s.last_name = row["last_name"].as<std::string>();
    s.department = row["department"].as<std::string>();
    s.email = row["email"].as<std::string>();
    s.created_at = row["created_at"].as<std::string>();
    return s;
}

bool StudentRepository::updateStudent(const std::string& studentNumber,
                                      const std::string& newDepartment,
                                      const std::string& newEmail) {
    StudentValidator::validateStudentNumber(studentNumber);
    StudentValidator::validateNonEmpty(newDepartment, "Department");
    StudentValidator::validateEmail(newEmail);

    pqxx::work txn(db_.getConnection());
    pqxx::result res = txn.exec_params(
        "UPDATE students SET department = $1, email = $2 WHERE student_number = $3;",
        newDepartment,
        newEmail,
        studentNumber
    );
    txn.commit();
    return res.affected_rows() > 0;
}

bool StudentRepository::deleteStudent(const std::string& studentNumber) {
    StudentValidator::validateStudentNumber(studentNumber);

    pqxx::work txn(db_.getConnection());
    pqxx::result res = txn.exec_params(
        "DELETE FROM students WHERE student_number = $1;",
        studentNumber
    );
    txn.commit();
    return res.affected_rows() > 0;
}

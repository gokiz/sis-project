#include "Database.hpp"
#include "Logger.hpp"
#include "StudentRepository.hpp"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include "CliParser.hpp"
#include <cstdlib>

namespace {
void printMenu() {
    std::cout << "\n========================================\n"
              << "   Student Information System (SIS)\n"
              << "========================================\n"
              << "1. Add Student\n"
              << "2. List All Students\n"
              << "3. Search Student by Number\n"
              << "4. Update Student Department & Email\n"
              << "5. Delete Student\n"
              << "0. Exit\n"
              << "Select an option: ";
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void printStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "[INFO] No student records found.\n";
        return;
    }
    std::cout << "\n" << std::left
              << std::setw(5) << "ID"
              << std::setw(15) << "Number"
              << std::setw(22) << "Full Name"
              << std::setw(22) << "Department"
              << "Email\n"
              << std::string(85, '-') << "\n";
    for (const auto& s : students) {
        std::cout << std::left
                  << std::setw(5) << s.id
                  << std::setw(15) << s.student_number
                  << std::setw(22) << (s.first_name + " " + s.last_name)
                  << std::setw(22) << s.department
                  << s.email << "\n";
    }
}

// Runs a single command from the command line and returns the exit code
int runCommand(const CliOptions& opts, StudentRepository& repo) {
    auto field = [&opts](const std::string& name) {
        auto it = opts.fields.find(name);
        return it == opts.fields.end() ? std::string() : it->second;
    };

    if (opts.command == "list") {
        printStudents(repo.getAllStudents());
        return 0;
    }

    const std::string num = field("id");
    if (opts.command == "add") {
        Student s{0, num, field("name"), field("surname"), field("dept"), field("email"), ""};
        repo.createStudent(s);
        Logger::info("Student created: " + num);
        return 0;
    }
    if (opts.command == "update") {
        auto current = repo.getStudentByNumber(num);
        if (current && repo.updateStudent(num,
                opts.fields.count("dept") ? field("dept") : current->department,
                opts.fields.count("email") ? field("email") : current->email)) {
            Logger::info("Student updated: " + num);
            return 0;
        }
    } else if (repo.deleteStudent(num)) {
        Logger::info("Student deleted: " + num);
        return 0;
    }

    Logger::error("No student found with number: " + num);
    return 1;
}
} // namespace

int main(int argc, char* argv[]) {
    CliOptions opts;
    try {
        opts = CliParser::parse(argc, argv);
    } catch (const CliArgumentError& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    if (opts.showHelp) {
        CliParser::printHelp(argv[0]);
        return 0;
    }
    if (opts.showVersion) {
        std::cout << "SIS CLI v1.0.0\n";
        return 0;
    }

    if (!opts.dbHost.empty()) {
        setenv("DB_HOST", opts.dbHost.c_str(), 1);
    }
    if (opts.dbPort > 0) {
        setenv("DB_PORT", std::to_string(opts.dbPort).c_str(), 1);
    }

    try {
        Database db;
        db.initializeSchema();
        StudentRepository repo(db);

        if (!opts.command.empty()) {
            return runCommand(opts, repo);
        }

        while (true) {
            printMenu();
            int choice = -1;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cerr << "[WARN] Invalid input. Please enter a number.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (choice == 0) {
                std::cout << "[INFO] Exiting SIS CLI. Goodbye!\n";
                break;
            }

            try {
                if (choice == 1) {
                    Student s;
                    s.student_number = readLine("Student Number: ");
                    s.first_name = readLine("First Name: ");
                    s.last_name = readLine("Last Name: ");
                    s.department = readLine("Department: ");
                    s.email = readLine("Email: ");

                    int id = repo.createStudent(s);
                    Logger::info("Student created with ID: " + std::to_string(id));
                } else if (choice == 2) {
                    printStudents(repo.getAllStudents());
                } else if (choice == 3) {
                    std::string num = readLine("Enter Student Number to search: ");
                    auto found = repo.getStudentByNumber(num);
                    if (found) {
                        std::cout << "[OK] Found: " << found->student_number << " | "
                                  << found->first_name << " " << found->last_name << " | "
                                  << found->department << " | " << found->email << "\n";
                    } else {
                        std::cout << "[INFO] Student not found.\n";
                    }
                } else if (choice == 4) {
                    std::string num = readLine("Enter Student Number to update: ");
                    std::string dept = readLine("New Department: ");
                    std::string email = readLine("New Email: ");
                    if (repo.updateStudent(num, dept, email)) {
                        Logger::info("Student updated: " + num);
                    } else {
                        std::cout << "[WARN] No student found with number: " << num << "\n";
                    }
                } else if (choice == 5) {
                    std::string num = readLine("Enter Student Number to delete: ");
                    if (repo.deleteStudent(num)) {
                        Logger::info("Student deleted: " + num);
                    } else {
                        std::cout << "[WARN] No student found with number: " << num << "\n";
                    }
                } else {
                    std::cout << "[WARN] Unknown option.\n";
                }
            } catch (const std::exception& opErr) {
                Logger::error(std::string("Operation failed (transaction rolled back): ") + opErr.what());
            }
        }
        return 0;
    } catch (const std::exception& e) {
        Logger::error(std::string("Application error: ") + e.what());
        return 1;
    }
}

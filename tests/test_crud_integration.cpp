#include "Database.hpp"
#include "StudentRepository.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    try {
        Database db;
        assert(db.isConnected() && "Database must be connected");
        db.initializeSchema();

        StudentRepository repo(db);
        const std::string testNum = "TEST99901";

        repo.deleteStudent(testNum);

        // 1. CREATE
        Student s{0, testNum, "Test", "Student", "Computer Engineering", "test99901@example.com", ""};
        int newId = repo.createStudent(s);
        assert(newId > 0 && "Inserted student ID must be positive");
        std::cout << "[PASS] Integration CREATE (ID=" << newId << ")\n";

        // 2. DUPLICATE CONSTRAINT CHECK
        bool duplicateCaught = false;
        try {
            repo.createStudent(s);
        } catch (const std::exception&) {
            duplicateCaught = true;
        }
        assert(duplicateCaught && "Duplicate student_number must throw exception");
        std::cout << "[PASS] Integration UNIQUE constraint enforcement\n";

        // 3. READ BY NUMBER & LIST ALL
        auto fetched = repo.getStudentByNumber(testNum);
        assert(fetched.has_value() && "Created student must be retrievable");
        assert(fetched->first_name == "Test");
        assert(fetched->email == "test99901@example.com");

        auto all = repo.getAllStudents();
        assert(!all.empty() && "Student list must not be empty");
        std::cout << "[PASS] Integration READ & LIST\n";

        // 4. UPDATE
        bool updated = repo.updateStudent(testNum, "Software Engineering", "updated99901@example.com");
        assert(updated && "Existing student update must return true");

        auto afterUpdate = repo.getStudentByNumber(testNum);
        assert(afterUpdate.has_value());
        assert(afterUpdate->department == "Software Engineering");
        assert(afterUpdate->email == "updated99901@example.com");
        std::cout << "[PASS] Integration UPDATE\n";

        // 5. DELETE
        bool deleted = repo.deleteStudent(testNum);
        assert(deleted && "Existing student delete must return true");
        assert(!repo.getStudentByNumber(testNum).has_value() && "Deleted student must no longer exist");
        assert(!repo.deleteStudent(testNum) && "Deleting non-existent student must return false");
        std::cout << "[PASS] Integration DELETE\n";

        std::cout << "[OK] All CRUD integration tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[FAIL] Integration test error: " << e.what() << "\n";
        return 1;
    }
}

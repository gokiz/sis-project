#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>
#include <memory>

class Database {
public:
	Database();
	~Database() = default;

	//Initializes the database schema (creates tables if they do not exist)
	void initializeSchema();

	//Checks whether the database connection is open and healthy
	bool isConnected() const;

	//Provides direct access to the active pqxx connection
	pqxx::connection& getConnection();
private:

	std::string buildConnectionString() const;
	std::unique_ptr<pqxx::connection> conn_;
};

#endif // DATABASE_HPP


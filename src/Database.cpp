#include "Database.h"
#include <iostream>

Database::Database(const std::string &dbName) : db(nullptr), databaseName(dbName)
{
}

Database::~Database()
{
    close();
}

bool Database::open()
{
    int result = sqlite3_open(databaseName.c_str(), &db);

    if (result != SQLITE_OK)
    {
        std::cout << "Failed to open database\n";
        return false;
    }

    std::cout << "Database Connected\n";

    return true;
}

void Database::close()
{
    if (db)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Database::execute(const std::string &sql)
{
    std::cout << "\n========== Executing SQL ==========\n";
    std::cout << sql << std::endl;

    char *errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage);

    if (result != SQLITE_OK)
    {
        std::cout << "SQLite Error: " << errorMessage << '\n';

        std::cout << errorMessage << std::endl;
        sqlite3_free(errorMessage);
        return false;
    }
    
    std::cout << "SQL executed successfully.\n";
    return true;
}

bool Database::initialize()
{
    std::string userTable = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL,
            role TEXT NOT NULL
        );
    )";

    if (!execute(userTable))
    {
        return false;
    }

    std::string carsTable = R"(
        CREATE TABLE IF NOT EXISTS cars (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            seller_id INTEGER NOT NULL,
            model_name TEXT NOT NULL,
            release_year INTEGER NOT NULL,
            type TEXT NOT NULL,
            price REAL NOT NULL,
            used_years INTEGER NOT NULL,
            owner_count INTEGER NOT NULL,
            FOREIGN KEY(seller_id) REFERENCES users(id)
        );
    )";

    if (!execute(carsTable))
    {
        return false;
    }

    return true;
}

sqlite3* Database::getConnection()
{
    return db;
}
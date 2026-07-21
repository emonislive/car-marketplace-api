#pragma once

#include <sqlite3.h>
#include <string>

class Database
{
public:
    Database(const std::string &dbName);
    ~Database();
    bool open();
    void close();
    bool execute(const std::string &sql);
    bool initialize();
    sqlite3* getConnection();

private:
    sqlite3 *db;
    std::string databaseName;
};


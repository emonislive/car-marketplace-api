#include "UserRepository.h"

UserRepository::UserRepository(Database &database) : database(database)
{
}

bool UserRepository::creatUser(const User &user)
{
    const char *sql = R"(
        INSERT INTO users
        (
            username,
            password,
            role
        )
        VALUES
        (
            ?, ?, ?
        );
    )";

    sqlite3_stmt *stmt = nullptr;

    if (sqlite3_prepare_v2(
        database.getConnection(),
        sql,
        -1,
        &stmt,
        nullptr) != SQLITE_OK)
    {
        return false;
    }
    sqlite3_bind_text(stmt, 1, user.username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, user.password.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, user.role.c_str(), -1, SQLITE_TRANSIENT);

    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return result == SQLITE_DONE;
}

bool UserRepository::usernameExists(const std::string &username)
{
    const char *sql = R"(
        SELECT id
        FROM users
        WHERE username = ?;
    )";

    sqlite3_stmt *stmt = nullptr;

    if (sqlite3_prepare_v2(
        database.getConnection(),
        sql,
        -1,
        &stmt,
        nullptr) != SQLITE_OK)
    {
        return false;
    }
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

    bool exists = sqlite3_step(stmt) == SQLITE_ROW;
    sqlite3_finalize(stmt);

    return exists;
}

std::optional<User> UserRepository::getUserByUsername(const std::string &username)
{
    const char* sql = R"(
        SELECT
            id,
            username,
            password,
            role
        FROM users
        WHERE username = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(
            database.getConnection(),
            sql,
            -1,
            &stmt,
            nullptr) != SQLITE_OK)
    {
        return std::nullopt;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_ROW)
    {
        sqlite3_finalize(stmt);
        return std::nullopt;
    }

    User user;

    user.id = sqlite3_column_int(stmt,0);
    user.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt,1));
    user.password = reinterpret_cast<const char*>(sqlite3_column_text(stmt,2));
    user.role = reinterpret_cast<const char*>(sqlite3_column_text(stmt,3));

    sqlite3_finalize(stmt);

    return user;
}

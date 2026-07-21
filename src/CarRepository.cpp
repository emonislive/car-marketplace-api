#include "CarRepository.h"
#include <iostream>
#include <vector>
#include <optional>

CarRepository::CarRepository(Database &database) : database(database)
{
}

bool CarRepository::addCar(const Car &car)
{
    // SQL
    const char *sql = R"(
        INSERT INTO cars (
            seller_id,
            model_name,
            release_year,
            type,
            price,
            used_years,
            owner_count
        )
        VALUES(
            ?, ?, ?, ?, ?, ?, ?
        );
    )";

    // Prepare
    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        database.getConnection(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (result != SQLITE_OK)
    {
        return false;
    }

    // binding
    sqlite3_bind_int(stmt, 1, car.seller_id);
    sqlite3_bind_text(stmt, 2, car.model_name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, car.release_year);
    sqlite3_bind_text(stmt, 4, car.type.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 5, car.price);
    sqlite3_bind_int(stmt, 6, car.used_years);
    sqlite3_bind_int(stmt, 7, car.owner_count);

    // execute
    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE)
    {
        std::cerr << "SQLite Error: " << sqlite3_errmsg(database.getConnection()) << '\n';

        sqlite3_finalize(stmt);

        return false;
    }
    
    sqlite3_finalize(stmt);
    return true;
}

std::vector<Car> CarRepository::getAllCars()
{
    std::vector<Car> cars;

    const char *sql = R"(
        SELECT
            id,
            seller_id,
            model_name,
            release_year,
            type,
            price,
            used_years,
            owner_count
        FROM cars; 
    )";

    sqlite3_stmt *stmt = nullptr;

    if (sqlite3_prepare_v2(
        database.getConnection(),
        sql,
        -1,
        &stmt,
        nullptr
    ) != SQLITE_OK)
    {
        return cars;
    }

    while(sqlite3_step(stmt) == SQLITE_ROW)
    {
        Car car;
        
        car.id = sqlite3_column_int(stmt, 0);
        car.seller_id = sqlite3_column_int(stmt, 1);
        car.model_name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        car.release_year = sqlite3_column_int(stmt, 3);
        car.type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        car.price = sqlite3_column_double(stmt, 5);
        car.used_years = sqlite3_column_int(stmt, 6);
        car.owner_count = sqlite3_column_int(stmt, 7);
        cars.push_back(car);
    }

    sqlite3_finalize(stmt);

    return cars; 
}

std::optional<Car> CarRepository::getCarById(int id)
{
    const char* sql = R"(
        SELECT
            id,
            seller_id,
            model_name,
            release_year,
            type,
            price,
            used_years,
            owner_count
        FROM cars 
        WHERE id = ?;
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

    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        Car car;

        car.id = sqlite3_column_int(stmt,0);
        car.seller_id = sqlite3_column_int(stmt,1);
        car.model_name = reinterpret_cast<const char*>(sqlite3_column_text(stmt,2));
        car.release_year = sqlite3_column_int(stmt,3);
        car.type = reinterpret_cast<const char*>(sqlite3_column_text(stmt,4));
        car.price = sqlite3_column_double(stmt,5);
        car.used_years = sqlite3_column_int(stmt,6);
        car.owner_count = sqlite3_column_int(stmt,7);

        sqlite3_finalize(stmt);

        return car;
    }
    sqlite3_finalize(stmt);

    return std::nullopt;
}

bool CarRepository::updateCar(int id, const Car &car)
{

    // SQL
    const char *sql = R"(
        UPDATE cars
        SET
            seller_id = ?,
            model_name = ?,
            release_year = ?,
            type = ?,
            price = ?,
            used_years = ?,
            owner_count = ?
        WHERE id = ?;
    )";

    // PREPARE
    sqlite3_stmt *stmt = nullptr;

    int result = sqlite3_prepare_v2(
        database.getConnection(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (result != SQLITE_OK)
    {
        std::cerr << "SQLite Prepare Error: " << sqlite3_errmsg(database.getConnection()) << '\n';

        return false;
    }

    //BIND
    sqlite3_bind_int(stmt, 1, car.seller_id);
    sqlite3_bind_text(stmt,2,car.model_name.c_str(),-1,SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, car.release_year);
    sqlite3_bind_text(stmt,4,car.type.c_str(),-1,SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 5, car.price);
    sqlite3_bind_int(stmt, 6, car.used_years);
    sqlite3_bind_int(stmt, 7, car.owner_count);
    // WHERE id = ?
    sqlite3_bind_int(stmt, 8, id);


    // EXECUTE
    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE)
    {
        std::cerr << "SQLite Error: " << sqlite3_errmsg(database.getConnection()) << '\n';

        sqlite3_finalize(stmt);
        return false;
    }

    // VALIDATE
    int rowAffected = sqlite3_changes(database.getConnection());

    sqlite3_finalize(stmt);

    return rowAffected > 0;
}

bool CarRepository::deleteCar(int id)
{
    const char *sql = R"(
        DELETE FROM cars
        WHERE id = ?;
    )";

    sqlite3_stmt *stmt = nullptr;

    int result = sqlite3_prepare_v2(
        database.getConnection(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (result != SQLITE_OK)
    {
        std::cerr << sqlite3_errmsg(database.getConnection()) << '\n';

        return false;
    }

    sqlite3_bind_int(stmt, 1, id);
    
    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE)
    {
        std::cerr << sqlite3_errmsg(database.getConnection()) << '\n';

        return false;
    }

    int rowAffected = sqlite3_changes(database.getConnection());

    sqlite3_finalize(stmt);
    
    return rowAffected > 0;
}
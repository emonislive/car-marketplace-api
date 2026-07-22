#pragma once

#include "Car.h"
#include "Database.h"
#include "CarSearchOptions.h"

#include <vector>
#include <iostream>
#include <optional>

class CarRepository
{
public:
    CarRepository(Database &database);

    // CREATE
    bool addCar(const Car &car);

    // READ
    std::vector<Car> getAllCars();
    std::optional<Car> getCarById(int id);

    // UPDATE
    bool updateCar(int id, const Car &car);

    // DELETE
    bool deleteCar(int id);

    // SEARCH
    std::vector<Car> searchCars(const CarSearchOptions &options);

    // COUNT
    int countCars(const CarSearchOptions &options);

private:
    Database &database;
};
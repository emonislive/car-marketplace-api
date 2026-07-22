#include <crow.h>

#include "Database.h"

#include "Car.h"
#include "CarRepository.h"
#include "CarValidator.h"

#include "User.h"
#include "UserRepository.h"
#include "UserValidator.h"

#include "PasswordHasher.h"

int main()
{
    Database database("../database/cars.db");

    if (!database.open())
        return -1;
    if (!database.initialize())
        return -1;

    std::cout << "Initialization completed.\n";

    CarRepository repository(database);
    UserRepository userRepository(database);

    crow::SimpleApp app;
    CROW_ROUTE(app, "/")
    ([]()
     { return "Hello Car Marketplace API!"; });

    // ? POST: ADD USED CAR LIST
    CROW_ROUTE(app, "/cars").methods(crow::HTTPMethod::POST)([&repository](const crow::request &req)
                                                             {
        // string to json parse
        auto body = crow::json::load(req.body);

        // validate json
        if (!body)
        {
            return crow::response(400, "Invalid JSON");
        }

        // convert json to c++ native type
        Car car; // create a object
        
        car.seller_id = body["seller_id"].i();
        car.model_name = body["model_name"].s();
        car.release_year = body["release_year"].i();
        car.type = body["type"].s();
        car.price = body["price"].d();
        car.used_years = body["used_years"].i();
        car.owner_count = body["owner_count"].i();
        
        // validation check
        std::string error = CarValidator::validator(car);
        
        if (!error.empty())
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = error;

            return crow::response(400, response);
        }
        // create Crow JSON to return JSON instead of plain text
        crow::json::wvalue response;

        // if succeed
        if (repository.addCar(car))
        {
            response["success"] = true;
            response["message"] = "Car added successfully";

            return crow::response(201, response);
        }

        // if failed
        response["success"] = false;
        response["message"] = "Failed to add car";

        return crow::response(500, response); });

    // ? GET: ALL CAR LIST
    CROW_ROUTE(app, "/cars").methods(crow::HTTPMethod::GET)([&repository](const crow::request &req)
                                                            {
        CarSearchOptions options;

        if (auto type = req.url_params.get("type")) options.type = std::string(type);
        if (auto seller = req.url_params.get("seller_id")) options.seller_id = std::stoi(seller);
        if (auto minPrice = req.url_params.get("min_price")) options.min_price = std::stod(minPrice);
        if (auto maxPrice = req.url_params.get("max_price")) options.max_price = std::stod(maxPrice);
        if (auto sort = req.url_params.get("sort"))
        {
            std::string value = sort;
            if (!value.empty() && value.front() == '-')
            {
                options.descending = true;
                value.erase(0, 1);
            }
            options.sort = value;
        }

        if (auto page = req.url_params.get("page")) options.page = std::stoi(page);
        if (auto limit = req.url_params.get("limit")) options.limit = std::stoi(limit);

        // Validation
        if (options.page < 1) options.page = 1;
        if (options.limit < 1) options.limit = 10;
        if (options.limit > 100) options.limit = 100;

        // Query Database
        auto cars = repository.searchCars(options);
        int total = repository.countCars(options);
        int totalPages = (total + options.limit - 1) / options.limit;
        bool hasNext = options.page < totalPages;
        bool hasPrevious = options.page > 1;

        // JSON Response
        crow::json::wvalue response;

        response["page"] = options.page;
        response["limit"] = options.limit;
        response["total"] = total;
        response["total_pages"] = totalPages;
        response["has_next"] = hasNext;
        response["has_previous"] = hasPrevious;

        for (size_t i = 0; i < cars.size(); i++)
        {
            response["data"][i]["id"] = cars[i].id;
            response["data"][i]["seller_id"] = cars[i].seller_id;
            response["data"][i]["model_name"] = cars[i].model_name;
            response["data"][i]["release_year"] = cars[i].release_year;
            response["data"][i]["type"] = cars[i].type;
            response["data"][i]["price"] = cars[i].price;
            response["data"][i]["used_years"] = cars[i].used_years;
            response["data"][i]["owner_count"] = cars[i].owner_count;
        }
        return crow::response(response); });

    // ? GET: CAR LIST BY ID
    CROW_ROUTE(app, "/cars/<int>").methods(crow::HTTPMethod::GET)([&repository](int id)
                                                                  {
        auto car = repository.getCarById(id);

        if (!car)
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = "Car not found";

            return crow::response(404, response);
        }

        crow::json::wvalue response;

        response["id"] = car->id;
        response["seller_id"] = car->seller_id;
        response["model_name"] = car->model_name;
        response["release_year"] = car->release_year;
        response["type"] = car->type;
        response["price"] = car->price;
        response["used_years"] = car->used_years;
        response["owner_count"] = car->owner_count;

        return crow::response(response); });

    // ? PUT: UPDATE CAR BY ID
    CROW_ROUTE(app, "/cars/<int>").methods(crow::HTTPMethod::PUT)([&repository](const crow::request &req, int id)
                                                                  {
        // Parse JSON
        auto body = crow::json::load(req.body);

        if (!body)
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = "Invalid JSON";

            return crow::response(400, response);
        }

        // Convert JSON to Car object
        Car car;
        
        car.seller_id = body["seller_id"].i();
        car.model_name = body["model_name"].s();
        car.release_year = body["release_year"].i();
        car.type = body["type"].s();
        car.price = body["price"].d();
        car.used_years = body["used_years"].i();
        car.owner_count = body["owner_count"].i();

        // Validate
        std::string error = CarValidator::validator(car);

        if (!error.empty())
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = error;

            return crow::response(400, response);
        }

        // Udpdate database
        if (repository.updateCar(id, car))
        {
            crow::json::wvalue response;

            response["success"] = true;
            response["message"] = "Car updated successfully.";

            return crow::response(200, response);
        }

        // Car not found
        crow::json::wvalue response;

        response["success"] = false;
        response["message"] = "Car not found.";

        return crow::response(404, response); });

    // ? DELETE: CAR LIST BY ID
    CROW_ROUTE(app, "/cars/<int>").methods(crow::HTTPMethod::DELETE)([&repository](int id)
                                                                     {
        crow::json::wvalue response;
        
        if (repository.deleteCar(id))
        {

            response["success"] = true;
            response["message"] = "Car deleted successfully.";

            return crow::response(200, response);
        }

        response["success"] = false;
        response["message"] = "Car not found.";

        return crow::response(404, response); });

    // ? POST: REGISTER USER
    CROW_ROUTE(app, "/register").methods(crow::HTTPMethod::POST)([&userRepository](const crow::request &req)
                                                                 {
        auto body = crow::json::load(req.body);

        if (!body) return crow::response(400, "Invalid JSON.");

        User user;
        
        user.username = body["username"].s();
        user.password = body["password"].s();
        // hash password
        user.password = PasswordHasher::hashPassword(user.password);
        user.role = body["role"].s();

        std::string error = UserValidator::validator(user);

        if(!error.empty())
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = error;
            
            return crow::response(400, response);
        }

        // Check duplicate
        if (userRepository.usernameExists(user.username))
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = "Username already exists.";

            return crow::response(400, response);
        }

        // Insert new used
        if (!userRepository.creatUser(user))
        {
            crow::json::wvalue response;
            
            response["success"] = false;
            response["message"] = "Failed to register user.";

            return crow::response(400, response);
        }

        crow::json::wvalue response;

        response["success"] = true;
        response["message"] = "User registered successfully.";

        return crow::response(201, response); });

    // ? POST: LOGIN 
    CROW_ROUTE(app, "/login").methods(crow::HTTPMethod::POST)
    ([&userRepository](const crow::request &req)
    {
        // Parse JSON
        auto body = crow::json::load(req.body);

        if (!body) return crow::response(400, "Invalid JSON.");

        // Read user text field
        std::string username = body["username"].s();
        std::string password = body["password"].s();

        // find/search user
        auto user = userRepository.getUserByUsername(username);
        
        // User exists or not check
        if (!user)
        {
            crow::json::wvalue response;

            response["success"] = false;
            response["message"] = "Invalid username or password.";

            return crow::response(401, response);
        }

        // Password verify
        bool valid = PasswordHasher::verifyPassword(password, user->password);

        if (!valid)
        {
            crow::json::wvalue response;
            
            response["success"] = false;
            response["message"] = "Invalid username or password.";

            return crow::response(401, response);
        }

        // Success
        crow::json::wvalue response;

        response["success"] = true;
        response["message"] = "Login successful.";
        response["username"] = user->username;
        response["role"] = user->role;

        return crow::response(200, response);

    });
    
    app.port(18080).multithreaded().run();

    return 0;
}
#include <crow.h>
#include "Database.h"
#include "Car.h"
#include "CarRepository.h"
#include "CarValidator.h"

int main() {
    Database database("../database/cars.db");

    if (!database.open())
    {
        return -1;
    }

    if (!database.initialize())
    {
        return -1;
    }

    std::cout << "Initialization completed.\n";

    CarRepository repository(database);
    

    crow::SimpleApp app;

    CROW_ROUTE(app, "/")
    ([]() {
        return "Hello Car Marketplace API!";
    });
    
    // ? POST: ADD USED CAR LIST
    CROW_ROUTE(app, "/cars").methods(crow::HTTPMethod::POST)
    ([&repository](const crow::request &req)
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

        return crow::response(500, response);
    });


    // ? GET: ALL CAR LIST
    CROW_ROUTE(app, "/cars").methods(crow::HTTPMethod::GET)
    ([&repository](){
        auto cars = repository.getAllCars();

        crow::json::wvalue response;

        for (size_t i = 0; i < cars.size(); i++)
        {
            response[i]["id"] = cars[i].id;
            response[i]["seller_id"] = cars[i].seller_id;
            response[i]["model_name"] = cars[i].model_name;
            response[i]["release_year"] = cars[i].release_year;
            response[i]["type"] = cars[i].type;
            response[i]["price"] = cars[i].price;
            response[i]["used_years"] = cars[i].used_years;
            response[i]["owner_count"] = cars[i].owner_count;
        }

        return crow::response(response);
    });


    // ? GET: CAR LIST BY ID
    CROW_ROUTE(app, "/cars/<int>").methods(crow::HTTPMethod::GET)
    ([&repository](int id){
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

        return crow::response(response);
    });


    // ? PUT: UPDATE CAR BY ID
    CROW_ROUTE(app, "/cars/<int>").methods(crow::HTTPMethod::PUT)
    ([&repository](const crow::request &req, int id){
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

        return crow::response(404, response);
    });


    // ? DELETE: CAR LIST BY ID
    CROW_ROUTE(app, "/cars/<int>").methods(crow::HTTPMethod::DELETE)
    ([&repository](int id)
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

        return crow::response(404, response);
    });




    app.port(18080).multithreaded().run();

    return 0;
}
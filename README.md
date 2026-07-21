# Car Marketplace REST API

A RESTful API for managing used car listings built with **C++**, **CrowCpp** web framework, and **SQLite3** database.

## Features

- **Full CRUD Operations** - Create, Read, Update, Delete car listings
- **Input Validation** - Validates seller ID, model name, price, release year, used years, and owner count
- **Layered Architecture** - Database → Repository → API layers for maintainability
- **SQL Injection Protection** - Uses parameterized queries
- **JSON Support** - Request/response handling with Crow's JSON library
- **Modern C++** - C++17 features including `std::optional`

## Tech Stack

- **C++17** - Core language
- **CrowCpp** - Web framework
- **SQLite3** - Database
- **CMake** - Build system

## API Endpoints

| Method | Endpoint | Description |
|--------|----------|-------------|
| POST | `/cars` | Add a new car listing |
| GET | `/cars` | Get all car listings |
| GET | `/cars/{id}` | Get a specific car by ID |
| PUT | `/cars/{id}` | Update a car listing |
| DELETE | `/cars/{id}` | Delete a car listing |

### Example Request Body (POST/PUT)

```json
{
    "seller_id": 1,
    "model_name": "Toyota Camry",
    "release_year": 2020,
    "type": "Sedan",
    "price": 25000.00,
    "used_years": 2,
    "owner_count": 1
}
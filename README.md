# Car Marketplace API

A RESTful API for a car marketplace built with C++ using the Crow web framework and SQLite database.

## Table of Contents
- [Features](#features)
- [Tech Stack](#tech-stack)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
- [Configuration](#configuration)
- [API Endpoints](#api-endpoints)
- [Usage Examples](#usage-examples)
- [Error Handling](#error-handling)
- [Development](#development)
- [License](#license)

## Features

- **User Management**
  - User registration with validation
  - User login with password verification
  - Role-based user types (admin, seller, buyer)

- **Car Listing Management**
  - Add new car listings
  - View all car listings with pagination
  - Get car details by ID
  - Update existing car listings
  - Delete car listings

- **Search & Filtering**
  - Filter by car type
  - Filter by seller ID
  - Filter by price range (min/max)
  - Sort by various fields (price, model, year, type)
  - Pagination support
  - Sorting order (ASC/DESC)

- **Security**
  - Password hashing using bcrypt
  - Input validation for all endpoints
  - SQL injection protection via prepared statements

## Tech Stack

- **Language**: C++17
- **Web Framework**: Crow
- **Database**: SQLite3
- **Libraries**:
  - nlohmann/json for JSON parsing
  - bcrypt for password hashing
  - OpenSSL for cryptography

## Project Structure

```
car-marketplace-api/
├── include/
│   ├── Car.h
│   ├── CarRepository.h
│   ├── CarSearchOptions.h
│   ├── CarValidator.h
│   ├── Database.h
│   ├── PasswordHasher.h
│   ├── User.h
│   ├── UserRepository.h
│   └── UserValidator.h
├── src/
│   ├── CarRepository.cpp
│   ├── CarValidator.cpp
│   ├── Database.cpp
│   ├── PasswordHasher.cpp
│   ├── UserRepository.cpp
│   └── UserValidator.cpp
├── external/
│   ├── Crow/
│   ├── jwt-cpp/
│   └── libbcrypt/
├── database/
│   └── cars.db
├── main.cpp
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Prerequisites

Before you begin, ensure you have the following installed:

- **CMake** (version 3.20 or higher)
- **C++ Compiler** with C++17 support (GCC 7+, Clang 5+, or MSVC 2017+)
- **SQLite3** development libraries
- **OpenSSL** development libraries

### Ubuntu/Debian
```bash
sudo apt update
sudo apt install -y build-essential cmake git libasio-dev libssl-dev libsqlite3-dev sqlite3 nlohmann-json3-dev
```


## Installation

### Clone the repository

```bash
git clone https://github.com/yourusername/car-marketplace-api.git
cd car-marketplace-api
```

### Create build directory

```bash
mkdir build && cd build
```

### Generate build files with CMake

```bash
cmake ..
```

### Build the project

```bash
make -j$(nproc)
```

### Run the application

```bash
./CarAPI
```

The server will start on port 18080.

## Configuration

The API uses a SQLite database located at `database/cars.db`. The database will be automatically created and initialized when the application runs for the first time.

### Database Schema

**Users Table:**

```sql
CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username TEXT NOT NULL UNIQUE,
    password TEXT NOT NULL,
    role TEXT NOT NULL
);
```

**Cars Table:**

```sql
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
```

## API Endpoints

### Base URL
```
http://localhost:18080
```

### Health Check

| Method | Endpoint | Description |
|--------|----------|-------------|
| GET    | /        | Hello message |

## User Endpoints

### Register a New User

```http
POST /register
```

**Request Body:**

```json
{
    "username": "john_doe",
    "password": "securepassword123",
    "role": "seller"
}
```

**Response (201 Created):**

```json
{
    "success": true,
    "message": "User registered successfully."
}
```

**Validation Rules:**
- Username: 3-30 characters, required
- Password: Minimum 8 characters, required
- Role: Must be admin, seller, or buyer

### Login

```http
POST /login
```

**Request Body:**

```json
{
    "username": "john_doe",
    "password": "securepassword123"
}
```

**Response (200 OK):**

```json
{
    "success": true,
    "message": "Login successful.",
    "username": "john_doe",
    "role": "seller"
}
```

## Car Endpoints

### Add a New Car

```http
POST /cars
```

**Request Body:**

```json
{
    "seller_id": 1,
    "model_name": "Tesla Model 3",
    "release_year": 2023,
    "type": "Electric",
    "price": 45000.00,
    "used_years": 1,
    "owner_count": 1
}
```

**Response (201 Created):**

```json
{
    "success": true,
    "message": "Car added successfully"
}
```

### Get All Cars (with Filters)

```http
GET /cars?type=Electric&min_price=30000&max_price=60000&sort=-price&page=1&limit=10
```

**Query Parameters:**

| Parameter | Type    | Description |
|-----------|---------|-------------|
| type      | string  | Filter by car type |
| seller_id | integer | Filter by seller ID |
| min_price | float   | Minimum price filter |
| max_price | float   | Maximum price filter |
| sort      | string  | Sort field (price, model_name, release_year, type) |
| -sort     | string  | Add - prefix for descending order |
| page      | integer | Page number (default: 1) |
| limit     | integer | Items per page (default: 20, max: 100) |

**Response (200 OK):**

```json
{
    "page": 1,
    "limit": 10,
    "total": 25,
    "total_pages": 3,
    "has_next": true,
    "has_previous": false,
    "data": [
        {
            "id": 1,
            "seller_id": 1,
            "model_name": "Tesla Model 3",
            "release_year": 2023,
            "type": "Electric",
            "price": 45000.00,
            "used_years": 1,
            "owner_count": 1
        }
    ]
}
```

### Get Car by ID

```http
GET /cars/{id}
```

**Response (200 OK):**

```json
{
    "id": 1,
    "seller_id": 1,
    "model_name": "Tesla Model 3",
    "release_year": 2023,
    "type": "Electric",
    "price": 45000.00,
    "used_years": 1,
    "owner_count": 1
}
```

### Update Car

```http
PUT /cars/{id}
```

**Request Body:**

```json
{
    "seller_id": 1,
    "model_name": "Tesla Model Y",
    "release_year": 2023,
    "type": "SUV",
    "price": 52000.00,
    "used_years": 0,
    "owner_count": 1
}
```

**Response (200 OK):**

```json
{
    "success": true,
    "message": "Car updated successfully."
}
```

### Delete Car

```http
DELETE /cars/{id}
```

**Response (200 OK):**

```json
{
    "success": true,
    "message": "Car deleted successfully."
}
```

## Usage Examples

### cURL Examples

**Register a User:**

```bash
curl -X POST http://localhost:18080/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "johndoe",
    "password": "securepass123",
    "role": "seller"
  }'
```

**Login:**

```bash
curl -X POST http://localhost:18080/login \
  -H "Content-Type: application/json" \
  -d '{
    "username": "johndoe",
    "password": "securepass123"
  }'
```

**Add a Car:**

```bash
curl -X POST http://localhost:18080/cars \
  -H "Content-Type: application/json" \
  -d '{
    "seller_id": 1,
    "model_name": "Honda Civic",
    "release_year": 2022,
    "type": "Sedan",
    "price": 25000.00,
    "used_years": 2,
    "owner_count": 1
  }'
```

**Get Cars with Filters:**

```bash
curl "http://localhost:18080/cars?type=Sedan&min_price=20000&max_price=30000&sort=-price&page=1&limit=20"
```

## Error Handling

The API returns appropriate HTTP status codes and error messages:

| Status Code | Description |
|-------------|-------------|
| 200         | Success |
| 201         | Resource Created |
| 400         | Bad Request (validation error) |
| 401         | Unauthorized |
| 404         | Resource Not Found |
| 500         | Internal Server Error |

**Error Response Format:**

```json
{
    "success": false,
    "message": "Error description here"
}
```

## Development

### Adding New Features
- Add new models in the `include/` directory
- Implement business logic in the `src/` directory
- Update `main.cpp` to add new routes
- Run CMake to rebuild

### Running Tests
Currently, the project uses manual testing. Future versions may include automated tests.

### Code Style
- Follow C++17 best practices
- Use meaningful variable names
- Document complex logic with comments
- Use the project's existing patterns for consistency

## Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## License

This project is licensed under the MIT License - see the LICENSE file for details.


## Acknowledgments

- Crow Framework - C++ web framework
- SQLite3 - Database engine
- nlohmann/json - JSON library for C++
- bcrypt - Password hashing library


## Future Plan
- Add JWT to the API
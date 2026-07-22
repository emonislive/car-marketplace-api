cmake_minimum_required(VERSION 3.20)

project(CarMarketplaceAPI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/Crow)
add_subdirectory(external/libbcrypt)
add_subdirectory(external/jwt-cpp)

find_package(SQLite3 REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(CarAPI
    main.cpp

    src/Database.cpp

    src/CarRepository.cpp
    src/CarValidator.cpp

    src/UserRepository.cpp
    src/UserValidator.cpp

    src/PasswordHasher.cpp
)

target_include_directories(CarAPI PRIVATE 
    include
    external/libbcrypt/include
)

target_link_libraries(CarAPI PRIVATE
    Crow::Crow
    SQLite::SQLite3
    bcrypt
    jwt-cpp
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)



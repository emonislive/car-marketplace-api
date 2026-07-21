cmake_minimum_required(VERSION 3.20)

project(CarMarketplaceAPI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/Crow)

find_package(SQLite3 REQUIRED)

add_executable(CarAPI
    main.cpp
    src/Database.cpp
    src/CarRepository.cpp
    src/CarValidator.cpp
)

target_include_directories(CarAPI PRIVATE include)

target_link_libraries(CarAPI PRIVATE
    Crow::Crow
    SQLite::SQLite3
)

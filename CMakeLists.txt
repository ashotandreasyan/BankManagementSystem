cmake_minimum_required(VERSION 3.21)
project(BankManagementSystem LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(BankManagementSystem main.cpp)
target_link_libraries(BankManagementSystem PRIVATE Qt6::Widgets Qt6::Sql)

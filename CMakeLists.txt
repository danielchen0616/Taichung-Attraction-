
cmake_minimum_required(VERSION 3.16)

project(TaichungTourism)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SQLiteCpp REQUIRED)

add_executable(main
    main.cpp
    Database.cpp
    AttractionRepository.cpp
    AttractionSearch.cpp
    UI.cpp
)

target_link_libraries(main PRIVATE SQLiteCpp)
AttractionSearch.cpp

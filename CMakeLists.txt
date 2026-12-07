cmake_minimum_required(VERSION 3.11)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(HorrorEye)

set(SOURCE_LIB
    src/EyeGenerator.cpp
    src/EyeSpecs.cpp
    src/Colorizer.cpp
    src/TerminalRenderer.cpp
    src/EyeAnimation.cpp
    src/MouseController.cpp
    )

add_library(horror_eye_functions STATIC ${SOURCE_LIB})

add_executable(main src/main.cpp)

target_Link_libraries(main
    PRIVATE
    horror_eye_functions
    nlohmann_json::nlohmann_json
)

target_include_directories(horror_eye_functions
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/includes
)

find_package(nlohmann_json 3.2.0 REQUIRED)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config/config.json 
    ${CMAKE_CURRENT_BINARY_DIR}/config/config.json COPYONLY
)

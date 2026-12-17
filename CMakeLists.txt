cmake_minimum_required(VERSION 3.21)
project(CampusRoute VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CAMPUSROUTE_BUILD_GUI "Build the Qt Widgets graphical application" ON)
option(CAMPUSROUTE_BUILD_TESTS "Build the core algorithm tests" ON)

add_library(campusroute_core
    src/core/CampusGraph.cpp
    src/core/CampusRepository.cpp
    src/core/EmergencyManager.cpp
    src/core/ShuttleManager.cpp
)
target_include_directories(campusroute_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(campusroute_core PRIVATE /W4)
else()
    target_compile_options(campusroute_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(CAMPUSROUTE_BUILD_GUI)
    find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)
    add_executable(CampusRoute
        src/gui/main.cpp
        src/gui/MainWindow.cpp
        src/gui/CampusMapWidget.cpp
    )
    target_include_directories(CampusRoute PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(CampusRoute PRIVATE campusroute_core Qt6::Widgets)
    set_target_properties(CampusRoute PROPERTIES WIN32_EXECUTABLE TRUE)
    add_custom_command(TARGET CampusRoute POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_CURRENT_SOURCE_DIR}/data
                $<TARGET_FILE_DIR:CampusRoute>/data)
endif()

if(CAMPUSROUTE_BUILD_TESTS)
    enable_testing()
    add_executable(CampusRouteCoreTests tests/core_tests.cpp)
    target_link_libraries(CampusRouteCoreTests PRIVATE campusroute_core)
    target_compile_definitions(CampusRouteCoreTests PRIVATE CAMPUSROUTE_DATA_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/data\")
    add_test(NAME CampusRouteCoreTests COMMAND CampusRouteCoreTests)
endif()

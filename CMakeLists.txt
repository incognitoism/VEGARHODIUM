cmake_minimum_required(VERSION 3.18)
project(vega_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)

# collect sources
file(GLOB_RECURSE SIM_HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hh)
file(GLOB_RECURSE SIM_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc)

# find packages
find_package(Threads REQUIRED)
find_package(Geant4 REQUIRED)   # requires Geant4 with CMake config available
find_package(nlohmann_json QUIET)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include ${Geant4_INCLUDE_DIRS})
link_directories(${Geant4_LIBRARY_DIRS})

add_executable(vega_sim ${SIM_SOURCES})
target_link_libraries(vega_sim PRIVATE ${Geant4_LIBRARIES} Threads::Threads)
target_compile_definitions(vega_sim PRIVATE ${Geant4_DEFINITIONS})

if(nlohmann_json_FOUND)
  target_link_libraries(vega_sim PRIVATE nlohmann_json::nlohmann_json)
endif()

# show helpful info
message(STATUS "Geant4 include dirs: ${Geant4_INCLUDE_DIRS}")
message(STATUS "Geant4 libraries: ${Geant4_LIBRARIES}")

# Ensure ActionInitialization is compiled into the main target
if (TARGET vega_sim)
  target_sources(vega_sim PRIVATE src/ActionInitialization.cc)
endif()

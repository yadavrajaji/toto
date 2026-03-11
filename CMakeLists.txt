cmake_minimum_required(VERSION 3.14)
project(TaskManagerApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Threads are required for Crow
find_package(Threads REQUIRED)

include(FetchContent)

# Asio is needed by Crow
FetchContent_Declare(
  asio
  GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
  GIT_TAG asio-1-28-0
)
FetchContent_MakeAvailable(asio)

FetchContent_Declare(
  Crow
  GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
  GIT_TAG v1.2.0
  GIT_SHALLOW TRUE
)
set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CROW_ENABLE_SSL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(Crow)

# Fetch SQLite amalgamation
FetchContent_Declare(
  sqlite3
  GIT_REPOSITORY https://github.com/azadkuh/sqlite-amalgamation.git
  GIT_TAG master
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(sqlite3)

# App target
add_executable(TaskManagerApp
  src/main.cpp
  src/db.cpp
)

target_include_directories(TaskManagerApp PRIVATE src)

# Link
target_link_libraries(TaskManagerApp PRIVATE 
  Crow::Crow 
  sqlite3
  Threads::Threads
)

cmake_minimum_required(VERSION 4.3.3)
project(note VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(date STATIC src/date.cpp)
target_include_directories(date PUBLIC include)

add_library(path STATIC src/path.cpp)
target_include_directories(path PUBLIC include)

add_library(sm_2 STATIC src/sm_2.cpp)
target_include_directories(sm_2 PUBLIC include)
target_link_libraries(sm_2 PRIVATE date)

add_library(add STATIC src/cmd/add.cpp)
target_include_directories(add PUBLIC include)
target_link_libraries(add PRIVATE date path)

add_library(edit STATIC src/cmd/edit.cpp)
target_include_directories(edit PUBLIC include)
target_link_libraries(edit PRIVATE path)

add_library(list STATIC src/cmd/list.cpp)
target_include_directories(list PUBLIC include)
target_link_libraries(list PRIVATE path)

add_library(quiz STATIC src/cmd/quiz.cpp)
target_include_directories(quiz PUBLIC include)
target_link_libraries(quiz PRIVATE date path sm_2 list)

add_library(subcommands STATIC src/cmd/subcommands.cpp)
target_include_directories(subcommands PUBLIC include)
target_link_libraries(subcommands PRIVATE add edit list quiz)

add_executable(note src/main.cpp)
target_include_directories(note PUBLIC include)
target_link_libraries(note PRIVATE subcommands)


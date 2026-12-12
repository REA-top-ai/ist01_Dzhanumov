cmake_minimum_required(VERSION 3.28)
project(idx_lst LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(idx_lst_lib
    lib/src/BinaryIO.cpp
    lib/src/List.cpp
    lib/src/Index.cpp
)
target_include_directories(idx_lst_lib PUBLIC lib/include)

foreach(app IN ITEMS list_builder index_builder index_search deduplicate_list)
    add_executable(${app} src/${app}.cpp)
    target_link_libraries(${app} PRIVATE idx_lst_lib)
endforeach()

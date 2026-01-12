cmake_minimum_required(VERSION 3.22)

project(algoComparasion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(core_src
        main.cpp

        src/CliController.cpp
        src/Graph.cpp
        src/GraphGenerator.cpp
        src/GraphParser.cpp
        src/DijkstraAlgorithm.cpp
        src/DeltaSteppingAlgorithm.cpp
        src/AlgorithmComparator.cpp
        src/DeltaSteppingSingleThreadAlgorithm.cpp
)

set(core_headers
        include/CliController.h
        include/Graph.h
        include/GraphGenerator.h
        include/GraphParser.h
        include/ShortestPathAlgorithm.h
        include/DijkstraAlgorithm.h
        include/DeltaSteppingAlgorithm.h
        include/AlgorithmComparator.h
        include/DeltaSteppingSingleThreadAlgorithm.h
)

add_executable(algoComparasion
        ${core_src}
        ${core_headers}
)

target_include_directories(algoComparasion
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
target_link_libraries(algoComparasion PRIVATE Threads::Threads)


if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU")
    target_compile_options(algoComparasion PRIVATE
            -Wall -Wextra -Wpedantic
            -Wunreachable-code
    )
elseif (MSVC)
    target_compile_options(algoComparasion PRIVATE
            /W4
            /utf-8
    )
endif()

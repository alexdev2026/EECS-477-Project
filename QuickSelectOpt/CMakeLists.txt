cmake_minimum_required(VERSION 3.10)
project(QuickSelectOpt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include the 'include' directory for header files
include_directories(include)

# Create the executable from source files
add_executable(quickselect_bench 
    src/main.cpp 
    src/DataGenerator.cpp
    src/QuickSelect.cpp
)
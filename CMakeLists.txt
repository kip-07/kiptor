cmake_minimum_required(VERSION 3.10)
project(FLTKTextEditor)

set(CMAKE_CXX_STANDARD 11)

# Find FLTK
find_package(FLTK REQUIRED)

# Include FLTK headers
include_directories(${FLTK_INCLUDE_DIRS})

# Create executable
add_executable(fltk_text_editor main.cpp)

# Link FLTK libraries
target_link_libraries(fltk_text_editor ${FLTK_LIBRARIES})
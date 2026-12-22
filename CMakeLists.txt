cmake_minimum_required(VERSION 3.20)

project(CppContainers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(vector_tests custom_vector_tests.cpp)
add_executable(ptr_tests unique_ptr_tests.cpp)

foreach(target vector_tests ptr_tests)
	target_compile_options(${target} PRIVATE
	    -Wall
		-Wextra
		-Wpedantic
		-g
		-O1
		-fsanitize=undefined,address
		-fno-omit-frame-pointer
	)

	target_link_options(${target} PRIVATE
		-fsanitize=undefined,address
	)
endforeach()

enable_testing()

add_test(NAME CustomVectorTests COMMAND vector_tests)
add_test(NAME UniquePtrTests COMMAND ptr_tests)

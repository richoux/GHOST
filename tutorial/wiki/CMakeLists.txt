cmake_minimum_required (VERSION 3.15)
project (ghost_tutorial_wiki)

set( CMAKE_VERBOSE_MAKEFILE on )

# The solver search loop is header-only: build user programs with optimisation unless told otherwise.
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# require a C++20-capable compiler
include(CheckCXXCompilerFlag)
CHECK_CXX_COMPILER_FLAG("-std=c++20" COMPILER_SUPPORTS_CXX20)
CHECK_CXX_COMPILER_FLAG("-std=c++2a" COMPILER_SUPPORTS_CXX2A)
CHECK_CXX_COMPILER_FLAG("/std:c++20" COMPILER_SUPPORTS_CXX20_WIN)
if(COMPILER_SUPPORTS_CXX20)
  set(CMAKE_CXX_FLAGS "-std=c++20")
elseif(COMPILER_SUPPORTS_CXX2A)
  set(CMAKE_CXX_FLAGS "-std=c++2a")
elseif(COMPILER_SUPPORTS_CXX20_WIN)
  set(CMAKE_CXX_FLAGS "/std:c++20")
else()
  message(STATUS "The compiler ${CMAKE_CXX_COMPILER} has no C++20 support. Please use a different C++ compiler.")
endif()

if(WIN32)
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /permissive-")
	INCLUDE_DIRECTORIES("C:/Program Files (x86)/ghost/include")
	link_directories("C:/Program Files (x86)/ghost/lib")
else()
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
endif()

if(APPLE)
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -isystem\ /usr/local/include")
endif()

if("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0 -fsanitize=address,undefined,leak")
	set(CMAKE_EXE_FLAGS_DEBUG "-fsanitize=address,undefined,leak")
endif()

## These two lines are the reason why we need CMake version 3.1.0+
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# add the targets
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

add_executable( tutorial_csp src/constraint_capacity.cpp src/constraint_at_least.cpp src/model_builder_sat.cpp src/main.cpp )
add_executable( tutorial_efsp src/constraint_capacity_ef.cpp src/constraint_at_least_ef.cpp src/model_builder_sat.cpp src/main.cpp )
add_executable( tutorial_cop src/constraint_capacity.cpp src/objective_max_value.cpp src/model_builder_opti.cpp src/main.cpp )
add_executable( tutorial_efop src/constraint_capacity_ef.cpp src/objective_max_value.cpp src/model_builder_opti.cpp src/main.cpp )

target_compile_definitions( tutorial_cop PUBLIC -DOPTIMIZATION )
target_compile_definitions( tutorial_efop PUBLIC -DOPTIMIZATION )

if(APPLE)
	find_package(gtest REQUIRED)
	find_library( GHOST_LIBRARY_DEBUG NAMES ghost_staticd ghostd
            PATHS   /usr/lib
                    /usr/lib64
                    /usr/local/lib
                    /usr/local/lib64
            PATH_SUFFIXES debug )

  find_library( GHOST_LIBRARY_RELEASE NAMES ghost_static ghost
            PATHS   /usr/lib
                    /usr/lib64
                    /usr/local/lib
                    /usr/local/lib64
            PATH_SUFFIXES release )

	if("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
		target_link_libraries(tutorial_csp ${GHOST_LIBRARY_DEBUG} Threads::Threads)
		target_link_libraries(tutorial_cop ${GHOST_LIBRARY_DEBUG} Threads::Threads)
		target_link_libraries(tutorial_efsp ${GHOST_LIBRARY_DEBUG} Threads::Threads)
		target_link_libraries(tutorial_efop ${GHOST_LIBRARY_DEBUG} Threads::Threads)
	else()
		target_link_libraries(tutorial_csp ${GHOST_LIBRARY_RELEASE} Threads::Threads)
		target_link_libraries(tutorial_cop ${GHOST_LIBRARY_RELEASE} Threads::Threads)
		target_link_libraries(tutorial_efsp ${GHOST_LIBRARY_RELEASE} Threads::Threads)
		target_link_libraries(tutorial_efop ${GHOST_LIBRARY_RELEASE} Threads::Threads)
	endif()
else()
	if("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
		target_link_libraries(tutorial_csp ghost Threads::Threads)
		target_link_libraries(tutorial_cop ghost Threads::Threads)
		target_link_libraries(tutorial_efsp ghost Threads::Threads)
		target_link_libraries(tutorial_efop ghost Threads::Threads)
	else()
		target_link_libraries(tutorial_csp ghost_static Threads::Threads)
		target_link_libraries(tutorial_cop ghost_static Threads::Threads)
		target_link_libraries(tutorial_efsp ghost_static Threads::Threads)
		target_link_libraries(tutorial_efop ghost_static Threads::Threads)
	endif()
endif()

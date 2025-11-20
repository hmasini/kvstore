cmake_minimum_required(VERSION 3.20)
project(KVStoreFI LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Option to enable fault injection explicitly
option(FI_ENABLED "Enable fault injection" ON)

add_library(kvstore
    src/storage/FileStorage.cpp
    src/core/KVStore.cpp
    src/util/FaultInjector.cpp
)

target_include_directories(kvstore PUBLIC src)

# Define ENABLE_FAULT_INJECTION macro in debug builds or if FI_ENABLED is ON
if(FI_ENABLED AND CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(kvstore PUBLIC ENABLE_FAULT_INJECTION=1)
else()
    target_compile_definitions(kvstore PUBLIC ENABLE_FAULT_INJECTION=0)
endif()

add_executable(kvstore_app src/main.cpp)
target_link_libraries(kvstore_app PRIVATE kvstore)

# Tests (optional)
add_executable(test_faults tests/test_faults.cpp)
target_link_libraries(test_faults PRIVATE kvstore)

add_executable(kvstore_tests tests/kvstore_tests.cpp)
target_link_libraries(kvstore_tests PRIVATE kvstore gtest_main)
enable_testing()
add_test(NAME KVStoreTests COMMAND kvstore_tests)

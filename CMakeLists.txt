cmake_minimum_required(VERSION 3.20)

project("Binary_Toolkit")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>"
    )
endif()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(third_party/googletest-1.18.0)

add_library(BinaryToolkit_lib STATIC
    "src/file_reader.cpp"
    "src/file_info.cpp"
    "src/hex_dump.cpp"
    "src/pattern_search.cpp"
    "src/statistics.cpp"
    "src/file_compare.cpp"
    "src/thread_pool.cpp"
    "src/error.cpp"
    "src/cli.cpp"
)

target_include_directories(BinaryToolkit_lib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

find_package(Threads REQUIRED)
target_link_libraries(BinaryToolkit_lib PUBLIC Threads::Threads)

add_executable(BinaryToolkit
    "app/main.cpp"
)

target_link_libraries(BinaryToolkit PRIVATE BinaryToolkit_lib)

add_executable(Binary_Toolkit_tests
    "tests/file_reader_test.cpp"
    "tests/file_info_test.cpp"
    "tests/hex_dump_test.cpp"
    "tests/pattern_search_test.cpp"
    "tests/statistics_test.cpp"
    "tests/file_compare_test.cpp"
    "tests/thread_pool_test.cpp"
    "tests/error_test.cpp"
    "tests/cli_test.cpp"
)

target_link_libraries(Binary_Toolkit_tests
    PRIVATE
    BinaryToolkit_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(Binary_Toolkit_tests)

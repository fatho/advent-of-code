include(doctest)   # provides doctest_discover_tests

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS day*_test.cpp)

add_executable(aoc_tests main.cpp
    ${TEST_SOURCES}
    parser_test.cpp)
target_link_libraries(aoc_tests PRIVATE aoc_days aoc_options doctest::doctest)
doctest_discover_tests(aoc_tests)
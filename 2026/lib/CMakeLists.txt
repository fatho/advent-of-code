add_library(aoc_core STATIC runner.cpp terminal.cpp cli.cpp)
target_include_directories(aoc_core PUBLIC include)
target_compile_features(aoc_core PUBLIC cxx_std_23)
target_link_libraries(aoc_core PRIVATE aoc_options)
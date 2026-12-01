cmake_minimum_required(VERSION 3.20)
project(advent_of_code_2026 LANGUAGES C)

# Strict C99: -std=c99 rather than -std=gnu99.
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(
    -Wall -Wextra -Wpedantic -Wshadow -Wstrict-prototypes -Wmissing-prototypes
    -Werror
)

option(AOC_SANITIZE "Build with AddressSanitizer and UBSan" ON)

# MinGW, CLion's default toolchain on Windows, has no AddressSanitizer.
# aoc.py already passes -DAOC_SANITIZE=OFF there; this also covers builds
# started from CLion, so its default profile works without changes.
if(AOC_SANITIZE AND MINGW)
    message(WARNING "MinGW has no AddressSanitizer, so sanitizers are off.")
    set(AOC_SANITIZE OFF)
endif()

if(AOC_SANITIZE)
    set(sanitizer_flags
        -fsanitize=address,undefined
        -fno-sanitize-recover=undefined
        -fno-omit-frame-pointer
        -g
    )
    add_compile_options(${sanitizer_flags})
    add_link_options(${sanitizer_flags})
endif()

# Put every program in one folder so aoc.py can find it.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# Puzzle inputs live in the repository's inputs/ folder, outside this project.
cmake_path(SET AOC_INPUTS_DIR NORMALIZE "${CMAKE_CURRENT_SOURCE_DIR}/../inputs")

enable_testing()

# Shared utilities, used by every day.
add_library(aoc STATIC common/aoc.c)
target_include_directories(aoc PUBLIC common)

# The small test harness used by the day tests.
add_library(aoc_check STATIC common/check.c)
target_link_libraries(aoc_check PUBLIC aoc)

add_executable(aoc_test common/aoc_test.c)
target_link_libraries(aoc_test PRIVATE aoc)
add_test(NAME common COMMAND aoc_test)

# Adds the targets for one day folder:
#   dayNN       prints the answers (reads inputs/dayNN/input.txt by default)
#   dayNN_test  checks the example answers, registered with CTest as dayNN
function(add_aoc_day day)
    set(input_dir "${AOC_INPUTS_DIR}/${day}")

    add_executable(${day} ${day}/main.c ${day}/solution.c)
    target_link_libraries(${day} PRIVATE aoc)
    target_compile_definitions(${day} PRIVATE AOC_INPUT_DIR="${input_dir}")

    add_executable(${day}_test ${day}/solution_test.c ${day}/solution.c)
    target_link_libraries(${day}_test PRIVATE aoc_check)
    target_compile_definitions(${day}_test PRIVATE AOC_INPUT_DIR="${input_dir}")

    add_test(NAME ${day} COMMAND ${day}_test)
    # check.h exits with 77 when a test cannot run (no example file, or no
    # expected answer yet), so CTest reports it as skipped, not passed.
    set_tests_properties(${day} PROPERTIES SKIP_RETURN_CODE 77)
endfunction()

# Pick up every dayNN/ folder. CONFIGURE_DEPENDS re-runs the search at build
# time, so a day added by `aoc.py new` is built without re-running CMake.
file(GLOB day_dirs LIST_DIRECTORIES true CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/day[0-9][0-9]"
)
foreach(day IN LISTS day_dirs)
    add_aoc_day(${day})
endforeach()

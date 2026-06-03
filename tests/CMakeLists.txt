include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.2
)
FetchContent_MakeAvailable(Catch2)

add_executable(receipt_parser_tests test_receipt_parser.cpp)
target_link_libraries(receipt_parser_tests PRIVATE receipt_parser Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(receipt_parser_tests)

# modules/stages/CMakeLists.txt
include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)
add_library(uincampus_stages
    src/organisme.cpp
    src/stage.cpp
    src/convention.cpp
    src/persistance.cpp)
target_include_directories(uincampus_stages PUBLIC include)
target_link_libraries(uincampus_stages
    PUBLIC uincampus_core
    PRIVATE uincampus_options nlohmann_json::nlohmann_json)
add_executable(uin-stages app/main.cpp)
target_link_libraries(uin-stages PRIVATE uincampus_stages uincampus_options nlohmann_json::nlohmann_json)
if(UINCAMPUS_BUILD_TESTS)
    add_executable(uincampus_stages_tests tests/...)
    target_link_libraries(uincampus_stages_tests PRIVATE
        uincampus_stages uincampus_options GTest::gtest_main GTest::gmock)
    gtest_discover_tests(uincampus_stages_tests)
endif()
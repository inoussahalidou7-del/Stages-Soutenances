# modules/stages/CMakeLists.txt

include(FetchContent)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_library(uincampus_stages
    src/organisme_accueil.cpp
    src/convention_stage.cpp
    src/stage.cpp
    src/gestionnaire_stage.cpp
    src/persistance.cpp
    src/offre_stage.cpp
    src/soutenance.cpp
    src/jury.cpp
    src/service_planning.cpp
    src/journal.cpp
)

target_include_directories(uincampus_stages PUBLIC include)
target_link_libraries(uincampus_stages
    PUBLIC uincampus_core
    PRIVATE uincampus_options nlohmann_json::nlohmann_json
)

add_executable(uin-stages app/main.cpp)
target_link_libraries(uin-stages PRIVATE
    uincampus_stages uincampus_options nlohmann_json::nlohmann_json
)

if(UINCAMPUS_BUILD_TESTS)
    add_executable(uincampus_stages_tests
        tests/test_stage.cpp
        tests/test_convention_stage.cpp
        tests/test_persistance.cpp)
       
    target_link_libraries(uincampus_stages_tests PRIVATE
        uincampus_stages
        uincampus_options
        nlohmann_json::nlohmann_json
        GTest::gtest_main
        GTest::gmock
    )

    include(GoogleTest)
    gtest_discover_tests(uincampus_stages_tests)

    add_executable(test_offre_stage tests/test_offre_stage.cpp)
    target_link_libraries(test_offre_stage PRIVATE
        uincampus_stages uincampus_options nlohmann_json::nlohmann_json
    )

    add_executable(test_jury tests/test_jury.cpp)
    target_link_libraries(test_jury PRIVATE
        uincampus_stages uincampus_options nlohmann_json::nlohmann_json
    )

    add_executable(test_soutenance tests/test_soutenance.cpp)
    target_link_libraries(test_soutenance PRIVATE
        uincampus_stages uincampus_options nlohmann_json::nlohmann_json
    )

    add_executable(test_service_planning tests/test_service_planning.cpp)
    target_link_libraries(test_service_planning PRIVATE
        uincampus_stages uincampus_options
    )
    add_test(NAME test_service_planning COMMAND test_service_planning)

endif()

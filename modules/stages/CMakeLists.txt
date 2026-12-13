# modules/stages/CMakeLists.txt

# 1. Installation des dépendances externes (nécessaire car on n'a pas de gestionnaire de paquets)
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

# 2. Le code du professeur (Section 6.2)
add_library(uincampus_stages
    src/organisme_accueil.cpp
    src/convention_stage.cpp
    src/stage.cpp
    src/gestionnaire_stage.cpp
    src/persistance.cpp
)

target_include_directories(uincampus_stages PUBLIC include)
target_link_libraries(uincampus_stages
    PUBLIC uincampus_core
    PRIVATE uincampus_options nlohmann_json::nlohmann_json
)

add_executable(uin-stages app/main.cpp)
# Note : J'ai ajouté nlohmann_json ici aussi, sinon main.cpp ne pourra pas lire persistance.hpp
target_link_libraries(uin-stages PRIVATE
    uincampus_stages uincampus_options nlohmann_json::nlohmann_json
)

# 3. Les tests (code du professeur avec GTest::gmock)
if(UINCAMPUS_BUILD_TESTS)
    add_executable(uincampus_stages_tests
        tests/test_stage.cpp
        tests/test_convention.cpp
        tests/test_persistance.cpp)
       
    target_link_libraries(uincampus_stages_tests PRIVATE
        uincampus_stages
        uincampus_options
        nlohmann_json::nlohmann_json
        GTest::gtest_main
        GTest::gmock)
       
    include(GoogleTest)
    gtest_discover_tests(uincampus_stages_tests)
endif()
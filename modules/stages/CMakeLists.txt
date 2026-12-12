# modules/stages/CMakeLists.txt
include(FetchContent)
# --- Installation de GoogleTest ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Pour Windows, éviter les conflits avec les versions de la bibliothèque standard
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)
add_library(uincampus_stages
    src/organisme_accueil.cpp
    src/stage.cpp
    src/convention_stage.cpp
    src/persistance.cpp
    src/gestionnaire_stage.cpp)
target_include_directories(uincampus_stages PUBLIC include)
target_link_libraries(uincampus_stages
    PUBLIC uincampus_core
    PRIVATE uincampus_options nlohmann_json::nlohmann_json)
add_executable(uin-stages app/main.cpp)
target_link_libraries(uin-stages PRIVATE uincampus_stages uincampus_options nlohmann_json::nlohmann_json)
if(UINCAMPUS_BUILD_TESTS)
    # --- Configuration des tests avec GoogleTest ---
# On active les tests
enable_testing()

# On crée un exécutable qui regroupe TOUS les fichiers de test
add_executable(uin-stages-tests
    tests/test_stage.cpp
    tests/test_convention.cpp
    tests/test_persistance.cpp
)

# On lie GoogleTest (gtest_main s'occupe de créer le main() automatiquement !)
target_link_libraries(uin-stages-tests PRIVATE
    uincampus_stages
    uincampus_options
    nlohmann_json::nlohmann_json
    GTest::gtest_main
    GTest::gmock
)

# On dit à CTest de découvrir les tests
include(GoogleTest)
gtest_discover_tests(uincampus-stages-tests)
endif()
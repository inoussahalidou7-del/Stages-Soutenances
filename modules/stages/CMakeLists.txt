include(FetchContent)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

FetchContent_MakeAvailable(json)

add_library(uincampus_stages
    src/organisme.cpp
    src/stage.cpp
    src/offre_stage.cpp
    src/convention.cpp
    src/jury.cpp
    src/soutenance.cpp
    src/service_planning.cpp
    src/persistance.cpp
)

target_include_directories(uincampus_stages
    PUBLIC include
)

target_link_libraries(uincampus_stages
    PUBLIC
        uincampus_core
        nlohmann_json::nlohmann_json
    PRIVATE
        uincampus_options
)

add_executable(uin-stages app/main.cpp)

target_link_libraries(uin-stages
    PRIVATE
        uincampus_stages
        uincampus_options
)

if(BUILD_TESTING)

    add_executable(test_organisme tests/test_organisme.cpp)
    target_link_libraries(test_organisme
        PRIVATE uincampus_stages uincampus_options
    )
    add_test(NAME test_organisme COMMAND test_organisme)

    add_executable(test_stage tests/test_stage.cpp)
    target_link_libraries(test_stage
        PRIVATE uincampus_stages uincampus_options
    )
    add_test(NAME test_stage COMMAND test_stage)

    add_executable(test_offre_stage tests/test_offre_stage.cpp)
    target_link_libraries(test_offre_stage
        PRIVATE uincampus_stages uincampus_options
    )
    add_test(NAME test_offre_stage COMMAND test_offre_stage)

    add_executable(test_jury tests/test_jury.cpp)
    target_link_libraries(test_jury PRIVATE uincampus_stages uincampus_options)
    add_test(NAME test_jury COMMAND test_jury)

    add_executable(test_soutenance tests/test_soutenance.cpp)
    target_link_libraries(test_soutenance PRIVATE uincampus_stages uincampus_options)
    add_test(NAME test_soutenance COMMAND test_soutenance)

    add_executable(test_service_planning tests/test_service_planning.cpp)
    target_link_libraries(test_service_planning PRIVATE uincampus_stages uincampus_options)
    add_test(NAME test_service_planning COMMAND test_service_planning)

endif()

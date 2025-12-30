add_executable(cityshield_tests
    test_gamecontroller.cpp
    test_fireincident.cpp
    test_gamecontroller_mock.cpp
)

target_link_libraries(cityshield_tests
    PRIVATE
    cityshield_core
    gtest
    gtest_main
    gmock
)

target_include_directories(cityshield_tests
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_test(NAME CityShieldTests COMMAND cityshield_tests)

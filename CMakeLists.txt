cmake_minimum_required(VERSION 3.15)
set(PATCH_VERSION "1" CACHE STRING "Patch version")
project(ip_filter VERSION 0.0.${PATCH_VERSION})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# add_executable(ip_filter main.cpp)
add_executable(print_ip print_ip.cpp)

include(CTest)

if(BUILD_TESTING)

    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(ip_test
        test/ip_test.cpp
    )

    target_include_directories(ip_test PRIVATE
        ${PROJECT_SOURCE_DIR}
    )

    target_link_libraries(ip_test PRIVATE
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(ip_test)

endif()

set(CPACK_GENERATOR DEB)
install(TARGETS print_ip RUNTIME DESTINATION bin)
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT "example@example.com")

include(CPack)

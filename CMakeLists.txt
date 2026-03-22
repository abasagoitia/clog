cmake_minimum_required(VERSION 3.28)
project(clog)

include(${PROJECT_SOURCE_DIR}/build-utils/cmake-libs/cunit.cmake)
include(${PROJECT_SOURCE_DIR}/build-utils/cmake-libs/doxygen.cmake)
include(${PROJECT_SOURCE_DIR}/build-utils/cmake-libs/codechecker.cmake)
include(${PROJECT_SOURCE_DIR}/build-utils/cmake-libs/general_utils.cmake)

option(ENABLE_CLOG_TESTS "Enables clog tests" OFF)
option(ENABLE_CLOG_DOCS "Enables clog documentation" OFF)

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release" )
    include(CPack)
    set(CPACK_PACKAGE_NAME "clog")
    set(CPACK_PACKAGE_VERSION ${CMAKE_PROJECT_VERSION})
endif ()


if (ENABLE_CLOG_DOCS)
    message(STATUS "Docs: ${ENABLE_CLOG_DOCS} building documentation")

    find_package(Doxygen
            REQUIRED dot
            OPTIONAL_COMPONENTS mscgen dia)

    set(DOXYGEN_GENERATE_HTML YES)
    set(DOXYGEN_GENERATE_MAN YES)
    set(DOXYGEN_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/output/docs/)
    set(DOXYGEN_EXCLUDE_PATTERNS "*/build*")
    doxygen_add_docs(doxygen ${PROJECT_SOURCE_DIR}
            COMMENT "Generating Documentation"
            ALL
    )


    install(DIRECTORY ${DOXYGEN_OUTPUT_DIRECTORY}/html DESTINATION docs/)
    install(DIRECTORY ${DOXYGEN_OUTPUT_DIRECTORY}/man DESTINATION usr/share/)

endif ()

add_subdirectory(${PROJECT_SOURCE_DIR}/include)

if(ENABLE_CLOG_TESTS)
    fetch_cunit()
    enable_testing()
    add_subdirectory(${PROJECT_SOURCE_DIR}/tests)
endif ()

if (ENABLE_CODECHECKER_CODECHECKER)
    run_codechecker()
endif ()
add_library(clog INTERFACE)
target_link_libraries(clog INTERFACE -static)
target_include_directories(clog INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

install(
        FILES clog.h
        CONFIGURATIONS Release
        DESTINATION include
)
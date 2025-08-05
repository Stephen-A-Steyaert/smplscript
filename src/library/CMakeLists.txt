file(GLOB_RECURSE LIB_SOURCES
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

file(GLOB_RECURSE LIB_HEADERS
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/**/*.hpp
)

message(STATUS "Sources: ${LIB_SOURCES}")
message(STATUS "Headers: ${LIB_HEADERS}")

add_library(smplscript_lib ${LIB_SOURCES} ${LIB_HEADERS})

target_include_directories(smplscript_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(smplscript_lib PUBLIC cxx_std_20)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    target_compile_options(smplscript_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

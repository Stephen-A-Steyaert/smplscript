add_executable(smplscript_tests test_main.cpp)

target_link_libraries(smplscript_tests PRIVATE smplscript_lib Catch2::Catch2WithMain)

target_include_directories(smplscript_tests PRIVATE ../src/library/include)

target_compile_features(smplscript_tests PRIVATE cxx_std_20)

include(CTest)
include(Catch)

catch_discover_tests(smplscript_tests)

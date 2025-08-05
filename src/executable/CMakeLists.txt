add_executable(smplscript main.cpp)

target_link_libraries(smplscript PRIVATE smplscript_lib)

target_include_directories(smplscript PRIVATE ../library/include)

target_compile_features(smplscript PRIVATE cxx_std_20)

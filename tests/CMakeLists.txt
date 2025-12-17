#[[    smplscript, A Simple Scripting Language for Beginners
       Copyright (C) 2025  Stephen Steyaert

       This program is free software: you can redistribute it and/or modify
       it under the terms of the GNU General Public License as published by
       the Free Software Foundation, either version 3 of the License, or
       (at your option) any later version.

       This program is distributed in the hope that it will be useful,
       but WITHOUT ANY WARRANTY; without even the implied warranty of
       MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
       GNU General Public License for more details.

       You should have received a copy of the GNU General Public License
       along with this program.  If not, see <https://www.gnu.org/licenses/>.
]]

include(CTest)

file(GLOB_RECURSE TEST_SOURCES
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

add_executable(smplscript_tests)

target_sources(
    smplscript_tests
    PRIVATE
    ${TEST_SOURCES}
)

target_link_libraries(smplscript_tests
    PRIVATE smplscript::library Catch2::Catch2WithMain
)

target_compile_features(smplscript_tests PRIVATE cxx_std_20)

include(Catch)

catch_discover_tests(smplscript_tests)

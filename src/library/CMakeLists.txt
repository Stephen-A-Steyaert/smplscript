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

file(GLOB_RECURSE LIB_SOURCES
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

add_library(library)

target_sources(library PRIVATE ${LIB_SOURCES})

target_include_directories(library PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(library PUBLIC cxx_std_20)

target_precompile_headers(library PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/common/common.hpp)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    target_compile_options(library PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(smplscript::library ALIAS library)

#
# Copyright (c) Contributors to the Open 3D Engine Project.
# For complete copyright and license terms please see the LICENSE at the root of this distribution.
#
# SPDX-License-Identifier: Apache-2.0 OR MIT
#

o3de_fetch_content(openddl-parser
    VERSION "0.5.2"
    LICENSE "MIT"
    # A fork of kimkulling/openddl-parser with the fixes of kimkulling/openddl-parser#104 (reads past the end of the input,
    # leaks) on its master, which O3DE's patch carried in part; go back to upstream once it has them.
    URL "https://github.com/FatStinkyPanda/openddl-parser/archive/fef121e91f1bb967b73c8910c8e38d86da9084a9.tar.gz"
    URL_HASH "30ec0fb313a4f8b9cc93c2b3ee0956d0cdd5da44eb21dc57e429e7a684f64e02"
    GIT "https://github.com/FatStinkyPanda/openddl-parser.git"
    GIT_HASH "fef121e91f1bb967b73c8910c8e38d86da9084a9"
    NO_ADD_SUBDIR
)
FetchContent_MakeAvailable(openddl-parser)

file(COPY
    "${openddl-parser_SOURCE_DIR}/include/"
    DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/Include"
)

o3de_disable_warnings()

ly_add_target(
    NAME openddl-parser STATIC
    NAMESPACE 3rdParty
    NO_UNITY
    FILES_CMAKE files.cmake
    INCLUDE_DIRECTORIES
        PUBLIC "${CMAKE_CURRENT_BINARY_DIR}/Include"
    COMPILE_DEFINITIONS
        PUBLIC OPENDDL_STATIC_LIBARY
        PRIVATE OPENDDLPARSER_BUILD
)

set_target_properties(openddl-parser PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    SYSTEM TRUE
)

target_compile_options(openddl-parser PRIVATE ${O3DE_COMPILE_OPTION_ENABLE_EXCEPTIONS})

ly_install_files(
    FILES
        LICENSE.txt
        PackageInfo.json
    DESTINATION Code/3rdParty/openddl-parser
)

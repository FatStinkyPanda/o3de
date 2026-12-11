#
# Copyright (c) Contributors to the Open 3D Engine Project.
# For complete copyright and license terms please see the LICENSE at the root of this distribution.
#
# SPDX-License-Identifier: Apache-2.0 OR MIT
#

# Note we do not use if(PAL_TRAIT_BUILD_TESTS_SUPPORTED) on this file.
# This is because that flag is used to determine if the tests themselves should be built or not
# But this is how you would build your own tests, and must be included in the installer, even if
# we don't include the tests in the installer.

o3de_pal_dir(pal_aztest_dir ${CMAKE_CURRENT_LIST_DIR}/AzTest/Platform/${PAL_PLATFORM_NAME} ${O3DE_ENGINE_RESTRICTED_PATH} ${LY_ROOT_FOLDER})

if (PAL_TRAIT_TEST_GOOGLE_TEST_SUPPORTED)
    # The platform layer (load a module, find a function): what the test runner needs, without the test frameworks.
    # The runner links only this, so it does not load gtest/benchmark itself: they belong to the test module it
    # loads and unloads.
    ly_add_target(
        NAME AzTest.Platform STATIC
        NAMESPACE AZ
        FILES_CMAKE
            AzTest/aztest_platform_files.cmake
            ${pal_aztest_dir}/platform_${PAL_PLATFORM_NAME_LOWERCASE}_platform_files.cmake
        INCLUDE_DIRECTORIES
            PUBLIC
                .
                ${pal_aztest_dir}
        BUILD_DEPENDENCIES
            PUBLIC
                AZ::AzCore
    )

    ly_add_target(
        NAME AzTest ${PAL_TRAIT_MONOLITHIC_DRIVEN_LIBRARY_TYPE}
        NAMESPACE AZ
        FILES_CMAKE
            AzTest/aztest_files.cmake
            ${pal_aztest_dir}/platform_${PAL_PLATFORM_NAME_LOWERCASE}_files.cmake
        COMPILE_DEFINITIONS
            PRIVATE
                AZTEST_EXPORTS
        INCLUDE_DIRECTORIES
            PUBLIC
                .
                ${pal_aztest_dir}
        BUILD_DEPENDENCIES
            PUBLIC
                3rdParty::googletest::GMock
                3rdParty::googletest::GTest
                3rdParty::GoogleBenchmark
                AZ::AzCore
                AZ::AzTest.Platform
        PLATFORM_INCLUDE_FILES
            ${pal_aztest_dir}/platform_${PAL_PLATFORM_NAME_LOWERCASE}.cmake
    )
endif()

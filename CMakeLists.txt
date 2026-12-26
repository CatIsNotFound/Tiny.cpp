cmake_minimum_required(VERSION 3.25)
project(Tiny LANGUAGES C CXX VERSION 0.4.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(TINY_BUILD_TEST "Build test module"                                 ON)
option(TINY_BUILD_DEMO "Build demo module"                                 ON)
option(TINY_GTEST_SRC  "Include Source code from local."                   ON)
option(TINY_USE_GPM    "Include gpm library for project (Only for linux)." OFF)
option(TINY_DOCS       "Include docs of this project."                     OFF)
option(TINY_BUILD_DT   "Build DateTime module"                             OFF)
option(TINY_BUILD_EV   "Build Events module"                               OFF)
option(TINY_BUILD_NET  "Build Net module"                                  OFF)
option(TINY_BUILD_OS   "Build OS module"                                   OFF)
option(TINY_BUILD_INI  "Build Ini Parser module"                           OFF)
option(TINY_BUILD_CMD  "Build Command Parser module"                       OFF)
option(TINY_BUILD_TUI  "Build TUI module"                                  OFF)
option(TINY_BUILD_ALL  "Build all of modules"                              ON)

if ((TINY_BUILD_TEST OR TINY_BUILD_DEMO) AND NOT TINY_BUILD_ALL)
    message("-- p.s: You had turn `TINY_BUILD_TEST` or `TINY_BUILD_DEMO` option ON!")
    message(FATAL_ERROR "-- Error: You haven't turn `TINY_BUILD_ALL` option ON!")
endif ()

message("-- Tiny.cpp is configuring...")
message("-- Build Test Module: ${TINY_BUILD_TEST}")
message("-- Build Demo Module: ${TINY_BUILD_DEMO}")
message("-- Build documents: ${TINY_DOCS}")
message("-- Build all library: ${TINY_BUILD_ALL}")
if (NOT TINY_BUILD_ALL)
    if (TINY_BUILD_DT)
        list(APPEND TINY_MODULES_LIST "DateTime")
    endif ()
    if (TINY_BUILD_EV)
        list(APPEND TINY_MODULES_LIST "Events")
    endif ()
    if (TINY_BUILD_NET)
        list(APPEND TINY_MODULES_LIST "Net")
    endif ()
    if (TINY_BUILD_OS)
        list(APPEND TINY_MODULES_LIST "OS")
    endif ()
    if (TINY_BUILD_INI)
        list(APPEND TINY_MODULES_LIST "INI")
    endif ()
    if (TINY_BUILD_CMD)
        list(APPEND TINY_MODULES_LIST "CMD")
    endif ()
    if (TINY_BUILD_TUI)
        list(APPEND TINY_MODULES_LIST "TUI")
    endif ()
    if (NOT TINY_MODULES_LIST)
        message("-- Build modules list: <NULL>")
    else ()
        message("-- Build modules list: ${TINY_MODULES_LIST}")
    endif ()
endif ()


message("-- Installation path: ${CMAKE_INSTALL_PREFIX}")
if (TINY_BUILD_TEST)
    message("-- p.s: To disabled building test module, please set '-DTINY_BUILD_TEST=OFF' option.")
    if (TINY_GTEST_SRC)
        message("-- p.s: If your GTest submodule is already installed by package manager, please set")
        message("--      '-DTINY_GTEST_SRC=OFF' option.")
    endif ()
endif ()

add_library(TinyIncludes INTERFACE)
set(TINY_INSTALL_TARGETS TinyIncludes)
target_include_directories(TinyIncludes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
)

if (TINY_BUILD_ALL OR TINY_BUILD_DT)
    add_library(DateTime STATIC
            src/DateTime/DateTime.hpp
            src/DateTime/DateTime.cpp
    )
    list(APPEND TINY_INSTALL_TARGETS DateTime)
    target_link_libraries(DateTime PUBLIC TinyIncludes)
endif ()

if (TINY_BUILD_ALL OR TINY_BUILD_EV)
    add_library(Events STATIC
            src/Events/Events.hpp
            src/Events/Events.cpp
    )
    list(APPEND TINY_INSTALL_TARGETS Events)
    if (WIN32)
        target_link_libraries(Events PUBLIC TinyIncludes)
    else ()
        target_link_libraries(Events PUBLIC pthread TinyIncludes)
    endif ()
endif ()

if (TINY_BUILD_ALL OR TINY_BUILD_NET)
    add_library(Net STATIC
            src/Net/Socket.hpp
            src/Net/Socket.cpp
            src/Net/SocketAdv.hpp
    )
    list(APPEND TINY_INSTALL_TARGETS Net)
    if (WIN32)
        target_link_libraries(Net PUBLIC ws2_32 TinyIncludes)
    else ()
        target_link_libraries(Net PUBLIC TinyIncludes)
    endif ()
endif ()

if (TINY_BUILD_ALL OR TINY_BUILD_OS)
    add_library(OS STATIC
            src/OS/File.hpp
            src/OS/File.cpp
            src/OS/System.hpp
            src/OS/System.cpp
    )
    list(APPEND TINY_INSTALL_TARGETS OS)
    if (WIN32)
        target_link_libraries(OS PUBLIC pdh advapi32 TinyIncludes)
    else ()
        target_link_libraries(OS PUBLIC pthread TinyIncludes)
    endif ()
endif ()

if (TINY_BUILD_ALL OR TINY_BUILD_CMD)
    add_library(CMD STATIC
            src/Parser/CommandParser.hpp
            src/Parser/CommandParser.cpp
    )
    list(APPEND TINY_INSTALL_TARGETS CMD)
    target_link_libraries(CMD PUBLIC TinyIncludes)
endif ()

if (TINY_BUILD_ALL OR TINY_BUILD_INI)
    add_library(INI STATIC
            src/Parser/IniParser.hpp
            src/Parser/IniParser.cpp
    )
    list(APPEND TINY_INSTALL_TARGETS INI)
    target_link_libraries(INI PUBLIC TinyIncludes)
endif ()

if (TINY_BUILD_ALL OR TINY_BUILD_TUI)
    if (TINY_USE_GPM)
        if (LINUX)
            find_path(GPM_INCLUDE_DIR
                    NAMES gpm.h
                    PATH_SUFFIXES gpm
            )

            find_library(GPM_LIBRARY
                    NAMES gpm
            )

        else()
            message(FATAL_ERROR "-- Error: You are not using Linux system! Please disabled the option \"TINY_USE_GPM\".")
        endif()
    endif()

    set(TINY_TUI_SRC_FILES
            src/TUI/Format.hpp
            src/TUI/Terminal.hpp
            src/TUI/Terminal.cpp
            src/TUI/Renderer.hpp
            src/TUI/Renderer.cpp
    )

    if (WIN32)
        list(APPEND TINY_TUI_SRC_FILES
            src/TUI/win/wcwidth.c
            src/TUI/win/wcwidth.h
        )
    endif ()

    add_library(TUI STATIC
            ${TINY_TUI_SRC_FILES}
    )
    list(APPEND TINY_INSTALL_TARGETS TUI)

    if (WIN32)
        target_compile_options(TUI PUBLIC "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
        target_link_libraries(TUI PUBLIC TinyIncludes)
    else ()
        if (LINUX AND TINY_USE_GPM)
            if (GPM_INCLUDE_DIR AND GPM_LIBRARY)
                message("-- Found library: libgpm")
                target_link_libraries(TUI PUBLIC ${GPM_LIBRARY} TinyIncludes)
                target_include_directories(TUI PUBLIC ${GPM_INCLUDE_DIR})
                target_compile_definitions(TUI PUBLIC TINY_CPP_USE_GPM=1)
            else ()
                message(FATAL_ERROR "-- Error: Can not found the libgpm package! Please install 'libgpm' package from package manager at first!")
            endif ()
        else ()
            target_link_libraries(TUI PUBLIC TinyIncludes)
        endif ()
    endif ()
endif ()

if (TINY_BUILD_ALL)
    add_library(Tiny STATIC
            src/Tiny.hpp
            src/Tiny.cpp
    )

    list(APPEND TINY_INSTALL_TARGETS Tiny)

    target_link_libraries(Tiny PUBLIC
            TinyIncludes
            DateTime
            Events
            Net
            OS
            INI
            CMD
            TUI
    )
endif ()

install(TARGETS ${TINY_INSTALL_TARGETS}
        EXPORT ${PROJECT_NAME}Targets
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
)

install(DIRECTORY src/
        DESTINATION include/${PROJECT_NAME}
        FILES_MATCHING
        PATTERN "*.hpp"
)

if (WIN32)
    install(DIRECTORY src/
            DESTINATION include/${PROJECT_NAME}
            FILES_MATCHING
            PATTERN "*.h"
    )
endif ()

if (TINY_DOCS)
    install(FILES
            LICENSE
            README.md
            README_zh.md
            DESTINATION share/${PROJECT_NAME}
    )

    install(DIRECTORY docs/
            DESTINATION share/${PROJECT_NAME}/docs
    )
endif ()

install(EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        NAMESPACE ${PROJECT_NAME}::
        DESTINATION lib/cmake/${PROJECT_NAME}
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)

configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        @ONLY
)
install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
        DESTINATION lib/cmake/${PROJECT_NAME}
)

if (TINY_BUILD_ALL AND TINY_BUILD_TEST)
    if (TINY_GTEST_SRC)
        message("-- Downloading Google test from \"https://github.com/google/googletest/archive/refs/heads/main.zip\"...")
        message("-- Press Ctrl+C to cancel.")
        include(FetchContent)
        FetchContent_Declare(
                googletest
                URL https://github.com/google/googletest/archive/refs/heads/main.zip
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    else ()
        message("-- Using specified path for Google test. ")
        find_package(GTest REQUIRED)
    endif ()
    add_subdirectory(test)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/test/assets ${CMAKE_BINARY_DIR}/bin/tests/assets
    )

    install(DIRECTORY ${CMAKE_BINARY_DIR}/bin/tests
            DESTINATION bin
    )

    install(DIRECTORY ${CMAKE_BINARY_DIR}/bin/gtests
            DESTINATION bin
    )
endif ()

if (TINY_BUILD_ALL AND TINY_BUILD_DEMO)
    add_subdirectory(demos)
    install(DIRECTORY ${CMAKE_BINARY_DIR}/bin/demos
            DESTINATION bin
    )
endif ()

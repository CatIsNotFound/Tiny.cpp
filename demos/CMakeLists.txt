cmake_minimum_required(VERSION 3.10)

enable_testing()

set(CMAKE_INCLUDE_CURRENT_DIR ON)

function(addModule NAME MODULE_LIST)
    add_executable(${NAME}
            ${ARGN}
    )
    set(${MODULE_LIST} ${${MODULE_LIST}} ${NAME} PARENT_SCOPE)
endfunction()

#########################################################################################

addModule(TestInput MY_MODULE
    TestInput/main.cpp
)

addModule(OSInfo MY_MODULE
    OSInfo/DemoOSInfo.cpp
)

addModule(Tree MY_MODULE
        Tree/main.cpp
)

addModule(List MY_MODULE
        List/main.cpp
)

addModule(du  MY_MODULE
        du/du.cpp
)

addModule(ping  MY_MODULE
        ping/main.cpp
)

addModule(read  MY_MODULE
        read/main.cpp
)

addModule(stat  MY_MODULE
        stat/main.cpp
)

#addModule(Edit  MY_MODULE
#        Edit/Editor.hpp
#        Edit/Editor.cpp
#        Edit/main.cpp
#)

#########################################################################################

foreach (MODULE IN ITEMS ${MY_MODULE})
    set_target_properties(${MODULE} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/demos
    )

    target_link_libraries(${MODULE}
            Tiny
    )

    add_test(${MODULE} COMMAND ${MODULE})
endforeach ()
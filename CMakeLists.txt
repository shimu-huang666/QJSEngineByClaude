cmake_minimum_required(VERSION 3.16)

project(QJSEngineByClaude VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Qml)

add_executable(QJSEngineByClaude
    main.cpp
    widget.h widget.cpp widget.ui
    scriptapi.h scriptapi.cpp
)

target_link_libraries(QJSEngineByClaude PRIVATE
    Qt6::Widgets
    Qt6::Qml
)

# 将 script.js 拷贝到构建目录
set(SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/script.js")
add_custom_command(TARGET QJSEngineByClaude POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SCRIPT_FILE}"
        "$<TARGET_FILE_DIR:QJSEngineByClaude>/script.js"
    COMMENT "Copying script.js to build directory"
)

# 将 lesson2.js 拷贝到构建目录
set(LESSON2_FILE "${CMAKE_CURRENT_SOURCE_DIR}/lesson2.js")
add_custom_command(TARGET QJSEngineByClaude POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${LESSON2_FILE}"
        "$<TARGET_FILE_DIR:QJSEngineByClaude>/lesson2.js"
    COMMENT "Copying lesson2.js to build directory"
)

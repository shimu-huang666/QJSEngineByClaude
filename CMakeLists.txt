cmake_minimum_required(VERSION 3.16)

project(QJSEngineDemo VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Qml)

add_executable(QJSEngineDemo
    main.cpp
    widget.h widget.cpp
    scriptapi.h scriptapi.cpp
)

target_link_libraries(QJSEngineDemo PRIVATE
    Qt6::Widgets
    Qt6::Qml
)

# 将 script.js 拷贝到构建目录
set(SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/script.js")
add_custom_command(TARGET QJSEngineDemo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SCRIPT_FILE}"
        "$<TARGET_FILE_DIR:QJSEngineDemo>/script.js"
    COMMENT "Copying script.js to build directory"
)

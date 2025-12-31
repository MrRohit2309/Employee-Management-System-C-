cmake_minimum_required(VERSION 3.16)
project(OopCourseProjectQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED) # change to Qt5 if using Qt5:
# find_package(Qt5 COMPONENTS Widgets REQUIRED)

qt_standard_project_setup()

set(SOURCES
    main.cpp
    mainwindow.cpp
    employee.cpp
    datamanager.cpp
)

set(HEADERS
    mainwindow.h
    employee.h
    datamanager.h
)

set(UIS
    mainwindow.ui
)

qt_add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${UIS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
# for Qt5:
# target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets)

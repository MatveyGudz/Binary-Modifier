cmake_minimum_required(VERSION 3.5)

project(Test_Project_Hmngbrd)

set(CMAKE_CXX_STANDARD 11)

# Найдите и подключите необходимые библиотеки Qt
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Включите автоматическую генерацию MOC-файлов
set(CMAKE_AUTOMOC ON)

# Укажите исходные файлы проекта
add_executable(Test_Project_Hmngbrd
    main.cpp
    filemodifier.h
    filemodifier.cpp
    mainwindow.h
    mainwindow.cpp
)

# Подключите библиотеки Qt к проекту
target_link_libraries(Test_Project_Hmngbrd Qt6::Core Qt6::Widgets)

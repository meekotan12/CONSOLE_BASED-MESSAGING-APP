cmake_minimum_required(VERSION 4.0)
project(tempoproj)

set(CMAKE_CXX_STANDARD 20)

add_executable(tempoproj main.cpp
        loginPage.h
        loginPage.cpp
        user.h
        user.cpp
        validation.h
        validation.cpp
        messagingModule.h
        message.h
        message.cpp
        messagingModule.cpp
        adminModule.h
        adminModule.cpp
)

target_link_libraries(tempoproj winmm)
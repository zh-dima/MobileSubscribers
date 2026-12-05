cmake_minimum_required(VERSION 3.16)

project(MobileSubscribers LANGUAGES CXX)

add_executable(MobileSubscribers
    main.cpp
    menus.cpp
    input.cpp
    storage.cpp
    subscribers.cpp
    users.cpp
)

if(MSVC)
    target_compile_options(MobileSubscribers PRIVATE /W4 /utf-8)
else()
    target_compile_options(MobileSubscribers PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(MobileSubscribers PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

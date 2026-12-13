cmake_minimum_required(VERSION 3.20)
project(SFML_Test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Wyszukiwanie SFML (wersja 3.x z MSYS2)
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)
find_package(Catch2 3 REQUIRED)

add_executable(gra
    gra/main.cpp
    gra/Enemy.cpp
    gra/Game.cpp
    gra/Object.cpp
    gra/Player.cpp
)
target_link_libraries(gra PRIVATE SFML::Graphics SFML::Window SFML::System)

# Kopiowanie folderu ./assets obok pliku wykonywalnego gry
add_custom_command(TARGET gra POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:gra>/assets
)

# Testy jednostkowe Catch2
add_executable(unit_tests
    test/test_game.cpp
    gra/Object.cpp
    gra/Player.cpp
    gra/Enemy.cpp
)
target_include_directories(unit_tests PRIVATE gra)
target_link_libraries(unit_tests PRIVATE
    Catch2::Catch2WithMain
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Na Windows/MSYS2 kopiujemy DLL-e powiązane z targetami obok unit_tests,
# aby catch_discover_tests oraz ctest mogły uruchomić binarkę bez błędu 0xc0000135
if(WIN32)
    add_custom_command(TARGET unit_tests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:unit_tests>
                $<TARGET_FILE_DIR:unit_tests>
        COMMAND_EXPAND_LISTS
    )
endif()

include(CTest)
include(Catch)
catch_discover_tests(unit_tests)
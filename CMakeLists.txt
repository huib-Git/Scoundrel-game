cmake_minimum_required(VERSION 3.16)
project(ScoundrilGame LANGUAGES CXX)

# C++ standaard instellen
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ============================================
# Dependencies automatisch downloaden
# ============================================

include(FetchContent)

# SDL3 automatisch downloaden en bouwen
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.10
    GIT_SHALLOW TRUE
)

# SDL3 configuratie
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)

# ============================================
# Je project executable
# ============================================

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/player.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link SDL3 aan je executable
target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL3::SDL3
)

# ============================================
# Platform-specifieke instellingen
# ============================================

if(APPLE)
    # macOS bundle resources en iconen indien nodig
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
    )
elseif(WIN32)
    # Windows specifieke instellingen
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# Kopieer SDL3 DLL naar output directory op Windows
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3-shared>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()
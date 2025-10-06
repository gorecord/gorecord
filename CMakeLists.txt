cmake_minimum_required(VERSION 3.16)
project(GoRecord)

# Configuration C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configuration pour Windows
if(WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    add_definitions(-D_WIN32_WINNT=0x0A00)
    add_definitions(-DNOMINMAX)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

# Inclure les répertoires
include_directories(${CMAKE_SOURCE_DIR}/src)

# Sources principales
set(SOURCES
    src/main.cpp
    src/core/config.cpp
    src/platform/platform.cpp
    src/integration/hybrid_client.cpp
)

# Créer l'exécutable
add_executable(gorecord ${SOURCES})

# Configuration pour Windows
if(WIN32)
    # Lier les bibliothèques Windows
    target_link_libraries(gorecord
        shell32
        user32
        advapi32
    )
    
    # Configuration de sortie (console app, pas WIN32)
    set_target_properties(gorecord PROPERTIES
        OUTPUT_NAME "gorecord"
    )
endif()

# Configuration de debug/release
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(gorecord PRIVATE DEBUG=1)
    set_target_properties(gorecord PROPERTIES
        COMPILE_FLAGS "-g -O0"
    )
else()
    target_compile_definitions(gorecord PRIVATE NDEBUG=1)
    set_target_properties(gorecord PROPERTIES
        COMPILE_FLAGS "-O3"
    )
endif()

# Installation
install(TARGETS gorecord
    RUNTIME DESTINATION bin
)

# Copier les ressources
install(DIRECTORY resources/
    DESTINATION resources
)

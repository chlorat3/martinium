cmake_minimum_required(VERSION 3.20)
project(ServerApp LANGUAGES CXX)

# Utiliser C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Si tu veux éviter les warnings flood, commente cette ligne
add_compile_options(-Wall -Wextra)

# Dossier include
include_directories(${CMAKE_SOURCE_DIR}/include)

# Ajouter les fichiers sources
add_executable(${PROJECT_NAME}
        src/main.cpp
        src/Client.cpp
)

# Si tu veux renommer l'exécutable
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "server")

# Windows specifics (désactiver certaines warnings sur send/recv)
if (WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()
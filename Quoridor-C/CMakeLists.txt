cmake_minimum_required(VERSION 3.10)
project(Quoridor_C C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(quoridor
    src/main.c
    src/menu.c
    src/joueur.c
    src/plateau.c
    src/deplacement.c
    src/deroulementJeu.c
    src/mur.c
    src/sauvegarde.c
    src/score.c
)

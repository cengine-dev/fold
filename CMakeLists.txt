# Fold — dominio C++ puro + testes (task 02).
#
# Mesmo desenho dos irmaos: a lib do jogo compila sem NENHUMA plataforma; a
# plataforma The-Forge builda a parte via MSBuild
# (src/platform/theforge/PC_VS2019).
#
# Tudo que e do JOGO mora sob o pacote `src/fold/`, e os includes sao
# qualificados — `#include "fold/domain/Pasture.h"`. O include dir e `src`.
cmake_minimum_required(VERSION 3.23)

project(Fold)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(FOLD_BUILD_TESTS "Build the test suite" ON)

# -----------------------------
# SEM cengine aqui, e isso e escolha.
#
# O dominio nao usa um modulo sequer da engine — nem o `collision2d`, que este
# jogo foi escolhido para exercitar. Ele entra no degrau 03, com a separacao
# entre ovelhas; a `camera2d`, no 09; o `anim`, no 11. Cada um no degrau que o
# forca, e nao antes.
#
# E nao ha alvo de `app`: `src/fold/app/` e header-only (GameRouter + estados) e
# nao tem um teste sequer — navegacao entre telas se valida jogando, e o MSBuild
# ja a compila junto do main.
# -----------------------------

file(GLOB_RECURSE DOMAIN_SOURCES
        "src/fold/domain/*.cpp" "src/fold/domain/*.h"
)

add_library(fold_domain STATIC ${DOMAIN_SOURCES})
target_include_directories(fold_domain PUBLIC src)

if(FOLD_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

#!/bin/sh
# Builds AppRecipes.JoltBirds.asi and its test. The compilers of llvm-mingw must be in PATH.
set -e
cd "$(dirname "$0")"
i686-w64-mingw32-clang -O2 -Wall -Wextra -Werror -shared -static -s -o AppRecipes.JoltBirds.asi jolt_birds.c
i686-w64-mingw32-clang -O1 -Wall -Wextra -static -o test_jolt_birds.exe test_jolt_birds.c

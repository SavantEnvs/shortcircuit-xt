#!/usr/bin/env bash
# Builds, from upstream's own CMake: (1) sanitized fuzz harnesses + -standalone reproducers into /mayhem,
# (2) the Catch2 suite (scxt-test) with normal flags in build/tests, for mayhem/test.sh.
# Offline-safe: every dependency is a git submodule already in the tree; nothing is fetched.
set -euo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE MAYHEM_JOBS COVERAGE_FLAGS
cd "$SRC"

COMMON=(-G Ninja -DCMAKE_BUILD_TYPE=
  -DSCXT_BUILD_VST3=OFF -DSCXT_BUILD_AUV2=OFF -DSCXT_BUILD_STANDALONE=OFF
  -DSCXT_USE_CLAP_WRAPPER_STANDALONE=OFF -DSCXT_SANITIZE=OFF -DSST_PLUGININFRA_FILESYSTEM_FORCE_PLATFORM=ON
  -DCMAKE_PROJECT_ShortcircuitXT_INCLUDE_BEFORE="$SRC/mayhem/mayhem_overrides.cmake"
  -DMAYHEM_SRC="$SRC")

# 1) sanitized project + harnesses. -O1 keeps fuzz speed reasonable; sanitizers and DWARF-3 on all code.
cmake -S . -B build/fuzz "${COMMON[@]}" -DMAYHEM_MODE=fuzz \
  -DSTANDALONE_FUZZ_MAIN="$STANDALONE_FUZZ_MAIN" -DMAYHEM_LSAN_OFF="$SRC/mayhem/lsan_off.cc" \
  -DCMAKE_C_FLAGS="-O1 -Wno-deprecated-declarations $SANITIZER_FLAGS -fsanitize=fuzzer-no-link $DEBUG_FLAGS" \
  -DCMAKE_CXX_FLAGS="-O1 -Wno-deprecated-declarations $SANITIZER_FLAGS -fsanitize=fuzzer-no-link $DEBUG_FLAGS" \
  -DCMAKE_EXE_LINKER_FLAGS="$SANITIZER_FLAGS"
cmake --build build/fuzz -j"$MAYHEM_JOBS" --target mayhem-harnesses

# 2) the upstream Catch2 suite, normal flags
cmake -S . -B build/tests "${COMMON[@]}" -DMAYHEM_MODE=tests \
  -DCMAKE_C_FLAGS="-O1 $COVERAGE_FLAGS" -DCMAKE_CXX_FLAGS="-O1 -Wno-deprecated-declarations $COVERAGE_FLAGS"
cmake --build build/tests -j"$MAYHEM_JOBS" --target scxt-test

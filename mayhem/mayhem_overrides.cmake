# Included before project() via CMAKE_PROJECT_ShortcircuitXT_INCLUDE_BEFORE (see mayhem/build.sh).
# Upstream's top-level CMake configures the JUCE/CLAP-wrapper plugin and UI libraries, which need JUCE and
# network downloads (clap-wrapper CPM) and have no untrusted-input surface. This leaves upstream's files
# untouched and skips exactly those subdirectories; everything scxt-core needs is configured as upstream does.
function(add_clap_juce_shim)
endfunction()

macro(add_subdirectory dir)
  set(_mh_skip FALSE)
  foreach(_s clap/clap-wrapper sst/sst-jucegui scxt-plugin clap-first melatonin_inspector sst/sst-clap-helpers)
    if("${dir}" STREQUAL "${_s}" OR "${dir}" STREQUAL "libs/${_s}" OR "${dir}" STREQUAL "${_s}")
      set(_mh_skip TRUE)
    endif()
  endforeach()
  if(_mh_skip)
    message(STATUS "mayhem: skipping ${dir}")
  elseif("${dir}" STREQUAL "tests" AND "${MAYHEM_MODE}" STREQUAL "fuzz")
    _add_subdirectory(${MAYHEM_SRC}/mayhem/harnesses harnesses)
  elseif("${dir}" STREQUAL "tests" AND NOT "${MAYHEM_MODE}" STREQUAL "tests")
    message(STATUS "mayhem: skipping ${dir}")
  else()
    _add_subdirectory(${ARGV})
    if("${dir}" STREQUAL "ogg")
      # libogg's ogg_sync_pageseek computes oy->data + oy->returned with data == NULL on a fresh sync
      # state (zero offset), so every Opus input trips UBSan pointer-overflow and no input gets past it.
      # Benign in practice: relax just that check, on libogg only (ASan and the rest of UBSan stay halting).
      target_compile_options(ogg PRIVATE -fno-sanitize=pointer-overflow)
    endif()
  endif()
endmacro()

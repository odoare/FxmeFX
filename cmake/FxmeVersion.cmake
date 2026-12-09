# ──────────────────────────────────────────────────────────────────────────
# FxmeVersion.cmake — the version comes from the git tag, nowhere else.
#
# Included before project(). Sets:
#   FXMEFX_VERSION_NUMBER   X.Y.Z, for project() and so for the hosts (VST3,
#                        AU, CLAP and the standalone need a plain number)
#   FXMEFX_VERSION_DISPLAY  what the window shows: "0.1.0" on the tag v0.1.0,
#                        "0.1.0-3-gabc1234" three commits after it,
#                        "0.0.0-dev" before any tag (or without git)
#
# The tag is the latest vX.Y.Z reachable from HEAD (git describe), the same
# pattern that triggers release.yml. -DFXMEFX_VERSION=X.Y.Z overrides it (both
# values then). CMake reconfigures by itself on a commit, a checkout or a new
# tag, so a local build never shows a stale version.
# ──────────────────────────────────────────────────────────────────────────

include_guard(GLOBAL)

set(FXMEFX_VERSION "" CACHE STRING "Override the version (X.Y.Z); empty: from the git tag")

if(FXMEFX_VERSION)
    if(NOT FXMEFX_VERSION MATCHES "^[0-9]+\\.[0-9]+\\.[0-9]+$")
        message(FATAL_ERROR "FXMEFX_VERSION must be X.Y.Z, got '${FXMEFX_VERSION}'")
    endif()
    set(_fx_version "${FXMEFX_VERSION}")
    set(_fx_display "${FXMEFX_VERSION}")
else()
    set(_fx_version "0.0.0")
    set(_fx_display "0.0.0-dev")
    find_package(Git QUIET)
    if(GIT_FOUND)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" describe --tags --match "v[0-9]*.[0-9]*.[0-9]*"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            OUTPUT_VARIABLE _fx_describe
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
            RESULT_VARIABLE _fx_git_result)
        # v0.1.0, or v0.1.0-3-gabc1234 after it.
        if(_fx_git_result EQUAL 0 AND _fx_describe MATCHES "^v([0-9]+\\.[0-9]+\\.[0-9]+)(-.*)?$")
            set(_fx_version "${CMAKE_MATCH_1}")
            string(SUBSTRING "${_fx_describe}" 1 -1 _fx_display)
        endif()

        # Reconfigure when HEAD moves (a commit, a checkout) or a tag appears.
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" rev-parse --absolute-git-dir
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            OUTPUT_VARIABLE _fx_git_dir
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
            RESULT_VARIABLE _fx_git_dir_result)
        if(_fx_git_dir_result EQUAL 0)
            set(_fx_watch "${_fx_git_dir}/HEAD" "${_fx_git_dir}/packed-refs" "${_fx_git_dir}/refs/tags")
            file(READ "${_fx_git_dir}/HEAD" _fx_head)
            if(_fx_head MATCHES "^ref: ([^\n]+)")
                list(APPEND _fx_watch "${_fx_git_dir}/${CMAKE_MATCH_1}")
            endif()
            foreach(_f IN LISTS _fx_watch)
                if(EXISTS "${_f}")
                    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_f}")
                endif()
            endforeach()
        endif()
    endif()
endif()

set(FXMEFX_VERSION_NUMBER "${_fx_version}")
set(FXMEFX_VERSION_DISPLAY "${_fx_display}")
message(STATUS "FxmeFX version ${FXMEFX_VERSION_DISPLAY} (hosts see ${FXMEFX_VERSION_NUMBER})")

# The version the top bars show, in a generated header (rewritten only when it
# changes, so a commit recompiles the editors, not the DSP): Common/Version.h
# includes it, and Common/CommonAssets.cmake puts its folder on the include
# path of every plugin. version.txt is for the release workflow (the check
# against the tag).
configure_file(${CMAKE_CURRENT_LIST_DIR}/FxmeFXVersion.h.in
               ${CMAKE_BINARY_DIR}/generated/FxmeFXVersion.h @ONLY)
file(WRITE ${CMAKE_BINARY_DIR}/version.txt "${FXMEFX_VERSION_NUMBER}\n")

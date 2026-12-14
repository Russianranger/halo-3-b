# cmake -DREPO=<checkout> -DOUT=<header> -P build_stamp.cmake: writes OUT, a header defining HALO3_BUILD_COMMIT (the
# checkout's commit, "+" when tracked files differ from it, "unknown" without git), only when that changes, so a build
# recompiles what includes it only for a new commit. Run at every build (CMakeLists.txt: halo3_build_stamp).
set(commit "unknown")
find_package(Git QUIET)
if(GIT_FOUND AND EXISTS "${REPO}")
  # safe.directory: a checkout another user owns (Termux's, read from proot's Debian) is still read
  execute_process(COMMAND "${GIT_EXECUTABLE}" -c safe.directory=* -C "${REPO}" rev-parse --short=7 HEAD
    OUTPUT_VARIABLE head RESULT_VARIABLE head_result OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  if(head_result EQUAL 0 AND head MATCHES "^[0-9a-f]+$")
    set(commit "${head}")
    execute_process(COMMAND "${GIT_EXECUTABLE}" -c safe.directory=* -C "${REPO}" status --porcelain
      --untracked-files=no OUTPUT_VARIABLE changes RESULT_VARIABLE status_result ERROR_QUIET)
    if(status_result EQUAL 0 AND NOT changes STREQUAL "")
      string(APPEND commit "+")
    endif()
  endif()
endif()
set(text "#define HALO3_BUILD_COMMIT \"${commit}\"\n")
set(old "")
if(EXISTS "${OUT}")
  file(READ "${OUT}" old)
endif()
if(NOT old STREQUAL text)
  file(WRITE "${OUT}" "${text}")
endif()

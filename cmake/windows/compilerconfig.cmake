include(compiler_common)

if (MINGW)
  add_compile_options(
    # x87-only float math like the original; clang's i686 default is SSE2 math
    -march=pentiumpro
    -mfpmath=387
  )
endif()

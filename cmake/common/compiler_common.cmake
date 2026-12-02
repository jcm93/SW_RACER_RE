set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
  add_compile_options(
    -Wno-multichar
    -Werror=incompatible-pointer-types
    -Werror=implicit-function-declaration
  )
endif()

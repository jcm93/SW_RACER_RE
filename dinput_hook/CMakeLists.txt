# add_link_options(-static -static-libgcc)

# ASan: instrument the vendored libs too. They share std::vector code with ours, and libc++'s
# container annotations false-positive across an instrumented/uninstrumented boundary (the runtime
# ignores options set from inside dinput.dll, so detect_container_overflow=0 is not an option).
# if (ENABLE_ASAN)
#     add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
# endif()

if(OS_WINDOWS)
  include(cmake/os-windows.cmake)
elseif(OS_MACOS)
  include(cmake/os-macos.cmake)
endif()

add_library(imgui STATIC
        imgui-1.91.1/imgui.cpp
)
target_include_directories(imgui PUBLIC imgui-1.91.1 imgui-1.91.1/misc/cpp imgui-1.91.1/backends)
target_link_libraries(imgui PUBLIC glfw)

add_subdirectory(glfw-master)

add_library(glad STATIC glad/src/glad.c)
target_include_directories(glad PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/glad/include)

set(FASTGLTF_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(fastgltf-0.9.x)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-DNDEBUG")

# Embed the GLSL shaders into the DLL so the GL renderer runs even when the
# assets/ directory is absent (issue #236). readFileAsString() falls back to
# these copies when a shader file is not found on disk.
set(EMBEDDED_SHADERS_HEADER ${CMAKE_CURRENT_BINARY_DIR}/generated/embedded_shaders.h)
file(GLOB SHADER_FILES ${CMAKE_CURRENT_SOURCE_DIR}/../assets/shaders/*.vert
                       ${CMAKE_CURRENT_SOURCE_DIR}/../assets/shaders/*.frag)
add_custom_command(
    OUTPUT ${EMBEDDED_SHADERS_HEADER}
    COMMAND ${PYTHON_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/generate_embedded_shaders.py
            ${CMAKE_CURRENT_SOURCE_DIR}/../assets/shaders ${EMBEDDED_SHADERS_HEADER}
    DEPENDS ${SHADER_FILES} ${CMAKE_CURRENT_SOURCE_DIR}/generate_embedded_shaders.py
    COMMENT "Embedding GLSL shaders into dinput_hook"
    VERBATIM
)
add_custom_target(generate_embedded_shaders ALL DEPENDS ${EMBEDDED_SHADERS_HEADER})

# Build-identity stamp compiled into the crash logger (see cmake/GenerateBuildId.cmake).
set(BUILD_ID_HEADER ${CMAKE_CURRENT_BINARY_DIR}/generated/build_id.h)
add_custom_target(generate_build_id ALL
    COMMAND ${CMAKE_COMMAND}
            -DSRC_DIR=${CMAKE_CURRENT_SOURCE_DIR}/..
            -DIN_FILE=${CMAKE_CURRENT_SOURCE_DIR}/../cmake/build_id.h.in
            -DOUT_FILE=${BUILD_ID_HEADER}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/../cmake/GenerateBuildId.cmake
    BYPRODUCTS ${BUILD_ID_HEADER}
    COMMENT "Stamping build identity (git revision)"
    VERBATIM
)

if (NOT USE_RELEASE_HOOK)
    add_library(dinput_hook SHARED
        ${EMBEDDED_SHADERS_HEADER}
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/generated/hook_generated.c
    )
    target_sources(dinput_hook
      PRIVATE
      ai_tuning.cpp
      ai_tuning.h
      audio_mix.cpp
      audio_mix.h
      collision_viewer.cpp
      collision_viewer.h
      config.cpp
      config.h
      crash_logger.cpp
      crash_logger.h
      custom_track_blocks.cpp
      custom_track_blocks.h
      custom_tracks.cpp
      custom_tracks.h
      debug_ui.cpp
      debug_ui.h
      dinput_hook.c
      gltf_utils.cpp
      gltf_utils.h
      gltf_validate.cpp
      gltf_validate.h
      hook_helper.cpp
      hook_helper.h
      imgui_utils.cpp
      imgui_utils.h
      main.cpp
      memsafety.cpp
      memsafety.h
      meshes.cpp
      meshes.h
      mod_registry.cpp
      mod_registry.h
      model_replacement.cpp
      model_replacement.h
      n64_shader.cpp
      n64_shader.h
      node_utils.cpp
      node_utils.h
      patch.cpp
      patch.h
      perf_stats.cpp
      perf_stats.h
      renderer_hook.cpp
      renderer_hook.h
      renderer_utils.cpp
      renderer_utils.h
      replacements.cpp
      replacements.h
      shaders_utils.cpp
      shaders_utils.h
      stb_image.h
      texture_replacement.cpp
      texture_replacement.h
      track_manifest.cpp
      track_manifest.h
      track_registry.cpp
      track_registry.h
      ui_transform.cpp
      ui_transform.h
      virtual_block.cpp
      virtual_block.h
    )
    target_sources(dinput_hook
      PRIVATE
      game_deltas/DirectX_delta.c
      game_deltas/DirectX_delta.h
      game_deltas/main_delta.c
      game_deltas/main_delta.h
      game_deltas/rdMaterial_delta.c
      game_deltas/rdMaterial_delta.h
      game_deltas/rdMatrix_delta.c
      game_deltas/rdMatrix_delta.h
      game_deltas/sithRender_delta.cpp
      game_deltas/sithRender_delta.h
      game_deltas/sony_pad_rumble.cpp
      game_deltas/sony_pad_rumble.h
      game_deltas/std3D_delta.cpp
      game_deltas/std3D_delta.h
      game_deltas/stdConsole_delta.cpp
      game_deltas/stdConsole_delta.h
      game_deltas/stdControl_delta.c
      game_deltas/stdControl_delta.h
      game_deltas/stdDisplay_delta.c
      game_deltas/stdDisplay_delta.h
      game_deltas/swrAssetBuffer_delta.cpp
      game_deltas/swrAssetBuffer_delta.h
      game_deltas/swrControl_delta.cpp
      game_deltas/swrControl_delta.h
      game_deltas/swrDisplay_delta.c
      game_deltas/swrDisplay_delta.h
      game_deltas/swrGamepadNav_delta.cpp
      game_deltas/swrGamepadNav_delta.h
      game_deltas/swrMain_delta.cpp
      game_deltas/swrMain_delta.h
      game_deltas/swrMain_smoothing.cpp
      game_deltas/swrMain_smoothing.h
      game_deltas/swrModel_delta.cpp
      game_deltas/swrModel_delta.h
      game_deltas/swrMultiplayer_delta.cpp
      game_deltas/swrMultiplayer_delta.h
      game_deltas/swrObjHang_delta.cpp
      game_deltas/swrObjHang_delta.h
      game_deltas/swrObjJdge_delta.cpp
      game_deltas/swrObjJdge_delta.h
      game_deltas/swrPlayerHUD_delta.cpp
      game_deltas/swrPlayerHUD_delta.h
      game_deltas/swrRace_delta.cpp
      game_deltas/swrRace_delta.h
      game_deltas/swrSound_delta.cpp
      game_deltas/swrSound_delta.h
      game_deltas/swrSpline_delta.cpp
      game_deltas/swrSpline_delta.h
      game_deltas/swrSprite_delta.cpp
      game_deltas/swrSprite_delta.h
      game_deltas/swrUI_delta.cpp
      game_deltas/swrUI_delta.h
      game_deltas/swrWeather_delta.cpp
      game_deltas/swrWeather_delta.h
      game_deltas/tracks_delta.c
      game_deltas/tracks_delta.h
      game_deltas/Window_delta.c
      game_deltas/Window_delta.h
      game_deltas/window_mode.h
    )
    target_sources(dinput_hook
      PRIVATE
      camera/camera.cpp
      camera/camera.h
      camera/player_camera.cpp
      camera/player_camera.h
    )
    target_sources(dinput_hook
      PRIVATE
      nv_dds/nv_dds.cpp
      nv_dds/nv_dds.h
    )
    set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/../src/generated/hook_generated.c PROPERTIES GENERATED TRUE)
    add_dependencies(dinput_hook generate_embedded_shaders generate_build_id)
    target_include_directories(dinput_hook PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
    # simdjson comes in with fastgltf (which links it) and is already built for this target, so the
    # manifest reader parses JSON without vendoring a second parser.
    target_include_directories(dinput_hook PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/fastgltf-0.8.0/deps/simdjson)
    target_compile_definitions(dinput_hook PRIVATE ENABLE_GLFW_INPUT_HANDLING=0)
    target_compile_definitions(dinput_hook PRIVATE ENABLE_GAMEPAD_NAV=1)
    target_compile_definitions(dinput_hook PRIVATE ENABLE_XINPUT_RUMBLE=1)
    target_link_libraries(dinput_hook PRIVATE swe1r_functions swe1r_globals swr_memsafety imgui kernel32  Dwmapi dxguid detours ddraw opengl32 glad glfw fastgltf bcrypt)
    target_link_options(dinput_hook PRIVATE "-Wl,--kill-at")

    if (GAME_DIR)
        set_target_properties(dinput_hook PROPERTIES
                OUTPUT_NAME dinput
                PREFIX ""
                RUNTIME_OUTPUT_DIRECTORY "${GAME_DIR}")
        if (ENABLE_ASAN AND SWR_ASAN_RUNTIME_DLLS)
            add_custom_command(TARGET dinput_hook POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SWR_ASAN_RUNTIME_DLLS} "${GAME_DIR}"
                    COMMENT "Deploying the ASan runtime next to dinput.dll")
        endif()
    else()
        message(WARNING "Set 'GAME_DIR' to the directory of the game to automatically place 'dinput.dll' there when building.")
    endif()
endif()

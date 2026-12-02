add_library(swe1r_functions OBJECT)

option(
  SWE1R_USE_SYSTEM_CSTDLIB
  "Build using the host's C standard library, rather than the statically linked one inside the original game executable"
  ON
)

if(OS_MACOS)
  include(cmake/os-macos.cmake)
endif()

target_sources(swe1r_functions
  PRIVATE
  engine_config.h
  FUN.c
  FUN.h
  hook_addresses.h
  hook.c
  hook.h
  macros.h
  main.c
  main.h
  stdPlatform.c
  stdPlatform.h
  swr.c
  swr.h
  triage.h
  types_a3d.h
  types_directx.h
  types_enums.h
  types.h
)

if(OS_WINDOWS)
  target_sources(swe1r_functions
    PRIVATE
    dllMain.c
    dllMainDInput.c
  )
endif()

target_sources(swe1r_functions
  PRIVATE
  Dss/sithMessage.c
  Dss/sithMessage.h
  Dss/sithMulti.c
  Dss/sithMulti.h
)

target_sources(swe1r_functions
  PRIVATE
  Engine/rdCamera.c
  Engine/rdCamera.h
  Engine/rdCanvas.c
  Engine/rdCanvas.h
  Engine/rdClip.c
  Engine/rdClip.h
  Engine/rdFont.c
  Engine/rdFont.h
  Engine/rdLight.c
  Engine/rdLight.h
  Engine/rdMaterial.c
  Engine/rdMaterial.h
  Engine/rdPuppet.c
  Engine/rdPuppet.h
  Engine/rdroid.c
  Engine/rdroid.h
  Engine/rdThing.c
  Engine/rdThing.h
  Engine/sithRender.c
  Engine/sithRender.h
)

target_sources(swe1r_functions
  PRIVATE
  General/stdBmp.c
  General/stdBmp.h
  General/stdColor.c
  General/stdColor.h
  General/stdConffile.c
  General/stdConffile.h
  General/stdEffect.c
  General/stdEffect.h
  General/stdFnames.c
  General/stdFnames.h
  General/stdHashTable.c
  General/stdHashTable.h
  General/stdLinkList.c
  General/stdLinkList.h
  General/stdMath.c
  General/stdMath.h
  General/stdMemory.c
  General/stdMemory.h
  General/stdString.c
  General/stdString.h
  General/utils.c
  General/utils.h
)

if(OS_WINDOWS)
  target_sources(swe1r_functions
    PRIVATE
    General/stdFileUtil.c
    General/stdFileUtil.h
  )
elseif(OS_MACOS)
  target_sources(swe1r_functions
    PRIVATE
    General/stdFileUtil_macOS.c
    General/stdFileUtil_macOS.h
  )
endif()

target_sources(swe1r_functions
  PRIVATE
  # generated/globals.c
  generated/globals.h
  generated/hook_generated.c
)

target_sources(swe1r_functions PRIVATE Gui/swrGui.c Gui/swrGui.h)

target_sources(swe1r_functions
  PRIVATE
  Main/swrControl.c
  Main/swrControl.h
  Main/swrMain.c
  Main/swrMain.h
  Main/swrMain2.c
  Main/swrMain2.h
)

target_sources(swe1r_functions
  PRIVATE
  Platform/cifr.h
  Platform/stdControl.c
  Platform/stdControl.h
  Platform/D3D/d3d.c
  Platform/D3d/d3d.h
)

if(OS_WINDOWS)
  target_sources(swe1r_functions
    PRIVATE
    Platform/wuRegistry.c
    Platform/wuRegistry.h
    Platform/std3D.c
    Platform/std3D.h
    Platform/a3d.c
    Platform/a3d.h
  )
elseif(OS_MACOS)
  target_sources(swe1r_functions
    PRIVATE
    Platform/wuRegistry_macOS.c
    Platform/wuRegistry_macOS.h
    Platform/std3D_macOS.c
    Platform/std3D_macOS.h
    Platform/a3d_macOS.c
    Platform/a3d_macOS.h
  )
endif()

if(NOT SWE1R_USE_SYSTEM_CSTDLIB)
  target_sources(swe1r_functions
    PRIVATE
    Platform/cstdlib.c
    Platform/cstdlib.h
  )
endif()

target_sources(swe1r_functions
  PRIVATE
  Primitives/rdMath.c
  Primitives/rdMath.h
  Primitives/rdMatrix.c
  Primitives/rdMatrix.h
  Primitives/rdModel.c
  Primitives/rdModel.h
  Primitives/rdParticle.c
  Primitives/rdParticle.h
  Primitives/rdPolyLine.c
  Primitives/rdPolyLine.h
  Primitives/rdPrimit2.c
  Primitives/rdPrimit2.h
  Primitives/rdPrimit3.c
  Primitives/rdPrimit3.h
  Primitives/rdSprite.c
  Primitives/rdSprite.h
  Primitives/rdVector.c
  Primitives/rdVector.h
)

target_sources(swe1r_functions
  PRIVATE
  Raster/rdCache.c
  Raster/rdCache.h
  Raster/rdFace.c
  Raster/rdFace.h
)

target_sources(swe1r_functions
  PRIVATE
  Swr/swrAssetBuffer.c
  Swr/swrAssetBuffer.h
  Swr/swrCam.h
  Swr/swrConfig.c
  Swr/swrConfig.h
  Swr/swrDisplay.c
  Swr/swrDisplay.h
  Swr/swrEvent.c
  Swr/swrEvent.h
  Swr/swrLoader.c
  Swr/swrLoader.h
  Swr/swrModel.c
  Swr/swrModel.h
  Swr/swrMultiplayer.c
  Swr/swrMultiplayer.h
  Swr/swrObj.c
  Swr/swrObj.h
  Swr/swrPlayerHUD.h
  Swr/swrRace.c
  Swr/swrRace.h
  Swr/swrRender.c
  Swr/swrRender.h
  Swr/swrSpline.c
  Swr/swrSpline.h
  Swr/swrSprite.c
  Swr/swrSprite.h
  Swr/swrText.c
  Swr/swrText.h
  Swr/swrUI.c
  Swr/swrUI.h
  Swr/swrViewport.c
  Swr/swrViewport.h
  Swr/swrWeather.c
  Swr/swrWeather.h
)

if(OS_WINDOWS)
  target_sources(swe1r_functions
    PRIVATE
    Swr/swrSound.c
    Swr/swrSound.h
  )
elseif(OS_MACOS)
  target_sources(swe1r_functions
    PRIVATE
    Swr/swrSound_macOS.c
    Swr/swrSound_macOS.h
  )
endif()

target_sources(swe1r_functions
  PRIVATE
  templates/globals.c.j2
  templates/globals.h.j2
  templates/hook_generated.c.j2
)

target_sources(swe1r_functions
  PRIVATE
  Unknown/rdMatrixStack.c
  Unknown/rdMatrixStack.h
)

target_sources(swe1r_functions
  PRIVATE
  Win95/std.c
  Win95/std.h
  Win95/stdComm.c
  Win95/stdComm.h
)

if(OS_WINDOWS)
  target_sources(swe1r_functions
    PRIVATE
    Win95/DirectX.c
    Win95/DirectX.h
    Win95/stdConsole.c
    Win95/stdConsole.h
    Win95/stdDisplay.c
    Win95/stdDisplay.h
    Win95/Window.c
    Win95/Window.h
  )
elseif(OS_MACOS)
  target_sources(swe1r_functions
    PRIVATE
    Win95/DirectX_macOS.c
    Win95/DirectX_macOS.h
    Win95/stdConsole_macOS.c
    Win95/stdConsole_macOS.h
    Win95/stdDisplay_macOS.c
    Win95/stdDisplay_macOS.h
    Win95/Window_macOS.c
    Win95/Window_macOS.h
  )
endif()


add_dependencies(swe1r_functions swe1r_globals)
target_include_directories(swe1r_functions PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(swe1r_functions PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/generated)
target_compile_definitions(swe1r_functions PUBLIC GLFW_INCLUDE_NONE=1)
target_link_libraries(swe1r_functions PUBLIC swe1r_globals swr_memsafety winmm Comctl32 glad glfw dxguid)

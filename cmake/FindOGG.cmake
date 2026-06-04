# FindOGG.cmake
# Locate Open CASCADE Geometry (OGG) installed at ../OGG relative to project root.

if(NOT DEFINED OGGSTUDIO_THIRDPARTY_DIR)
    get_filename_component(OGGSTUDIO_THIRDPARTY_DIR "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
endif()

set(OGG_BASE "${OGGSTUDIO_THIRDPARTY_DIR}/OGG")

if(NOT EXISTS "${OGG_BASE}/build/inc")
    message(FATAL_ERROR "OGG headers not found at ${OGG_BASE}/build/inc")
endif()

set(OGG_INCLUDE_DIRS "${OGG_BASE}/build/inc" CACHE PATH "OGG include directories")

set(OGG_LIBRARY_DIR "${OGG_BASE}/build/win64/vc14/lib")

# Core + Math + Geometry
set(OGG_LIBRARIES
    TKernel TKMath TKG2d TKG3d TKGeomBase TKGeomAlgo
    TKBRep TKPrim TKTopAlgo TKBool
    TKV3d TKOpenGl TKService
    TKCDF TKLCAF TKCAF TKVCAF TKStd
)

# let CMake resolve full paths
foreach(lib ${OGG_LIBRARIES})
    find_library(${lib}_LIBRARY ${lib} PATHS "${OGG_LIBRARY_DIR}" NO_DEFAULT_PATH)
    if(NOT ${lib}_LIBRARY)
        message(FATAL_ERROR "OGG library ${lib} not found in ${OGG_LIBRARY_DIR}")
    endif()
    list(APPEND OGG_LIBRARIES_RESOLVED "${${lib}_LIBRARY}")
endforeach()

set(OGG_LIBRARIES ${OGG_LIBRARIES_RESOLVED} CACHE STRING "OGG libraries" FORCE)
set(OGG_FOUND TRUE CACHE BOOL "OGG found" FORCE)

message(STATUS "OGG include: ${OGG_INCLUDE_DIRS}")
message(STATUS "OGG libraries: ${OGG_LIBRARIES}")

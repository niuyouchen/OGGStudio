cmake_minimum_required(VERSION 3.16)
project(OGGStudio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# ============================================================
# Qt6
# ============================================================
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# ============================================================
# OGG (Open CASCADE Geometry Kernel)
# ============================================================
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")
find_package(OGG REQUIRED)

# ============================================================
# SARibbon (Ribbon UI Framework) — direct paths (not installed)
# ============================================================
set(SARIBBON_SRC_DIR "${OGGSTUDIO_THIRDPARTY_DIR}/SARibbon/src/SARibbonBar")
set(SARIBBON_LIB_DIR "${OGGSTUDIO_THIRDPARTY_DIR}/SARibbon/build/lib/Release")
set(SARIBBON_BIN_DIR "${OGGSTUDIO_THIRDPARTY_DIR}/SARibbon/build/bin/Release")

add_library(SARibbonBar_SHARED SHARED IMPORTED)
set_target_properties(SARibbonBar_SHARED PROPERTIES
    IMPORTED_LOCATION "${SARIBBON_BIN_DIR}/SARibbonBar.dll"
    IMPORTED_IMPLIB   "${SARIBBON_LIB_DIR}/SARibbonBar.lib"
)

# ============================================================
# Source files
# ============================================================
set(SOURCES
    app/main.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/SpherePanel.h
    src/ui/SpherePanel.cpp
    src/viewer/OcctWidget.h
    src/viewer/OcctWidget.cpp
    src/modeling/SphereDriver.h
    src/modeling/SphereDriver.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src
    ${OGG_INCLUDE_DIRS}
    ${SARIBBON_SRC_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets
    SARibbonBar_SHARED
    ${OGG_LIBRARIES}
)

# ============================================================
# Windows GUI app (no console)
# ============================================================
set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE TRUE
)

# ============================================================
# Post-build: deploy DLLs to output directory
# ============================================================
set(OGG_BIN_DIR "${OGGSTUDIO_THIRDPARTY_DIR}/OGG/build/win64/vc14/bin")

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    # Copy OGG DLLs
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${OGG_BIN_DIR}/TKernel.dll"
        "${OGG_BIN_DIR}/TKMath.dll"
        "${OGG_BIN_DIR}/TKG2d.dll"
        "${OGG_BIN_DIR}/TKG3d.dll"
        "${OGG_BIN_DIR}/TKGeomBase.dll"
        "${OGG_BIN_DIR}/TKGeomAlgo.dll"
        "${OGG_BIN_DIR}/TKBRep.dll"
        "${OGG_BIN_DIR}/TKPrim.dll"
        "${OGG_BIN_DIR}/TKTopAlgo.dll"
        "${OGG_BIN_DIR}/TKBool.dll"
        "${OGG_BIN_DIR}/TKV3d.dll"
        "${OGG_BIN_DIR}/TKOpenGl.dll"
        "${OGG_BIN_DIR}/TKService.dll"
        "${OGG_BIN_DIR}/TKCDF.dll"
        "${OGG_BIN_DIR}/TKLCAF.dll"
        "${OGG_BIN_DIR}/TKCAF.dll"
        "${OGG_BIN_DIR}/TKVCAF.dll"
        "${OGG_BIN_DIR}/TKStd.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    # Copy SARibbon DLL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SARIBBON_BIN_DIR}/SARibbonBar.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    # Deploy Qt DLLs
    COMMAND C:/Qt/6.7.2/msvc2019_64/bin/windeployqt "$<TARGET_FILE:${PROJECT_NAME}>"
        --no-translations --no-compiler-runtime --no-system-d3d-compiler
    COMMENT "Deploying runtime DLLs..."
)

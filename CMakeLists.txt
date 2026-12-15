cmake_minimum_required(VERSION 3.24)
project(reml_native LANGUAGES C)
include(CTest)

set(available textlayout gpusurface draw gamehost audiohost audiomix
    windowhost uisurface imebridge uicomponents accessibilitybridge filedialogbridge atomicwrite)
if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    list(APPEND available pathwatch)
endif()
set(NATIVE_LIBRARIES "textlayout" CACHE STRING "Semicolon-separated selection: ${available}")
if(NOT NATIVE_LIBRARIES)
    message(FATAL_ERROR "Select at least one library with NATIVE_LIBRARIES")
endif()
foreach(name IN LISTS NATIVE_LIBRARIES)
    if(NOT name IN_LIST available)
        message(FATAL_ERROR "Unknown library '${name}'. Available: ${available}")
    endif()
endforeach()

# The two standalone configurations disable different miniaudio features.
# Supply a single implementation with both sets of APIs when linking them together.
if("audiohost" IN_LIST NATIVE_LIBRARIES AND "audiomix" IN_LIST NATIVE_LIBRARIES)
    find_path(MINIAUDIO_DIR miniaudio.h REQUIRED)
    file(SHA256 "${MINIAUDIO_DIR}/miniaudio.h" header_sha)
    file(SHA256 "${MINIAUDIO_DIR}/LICENSE" license_sha)
    if(NOT header_sha STREQUAL "6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e"
       OR NOT license_sha STREQUAL "457f1b500e0adf6bc059edddfa78a2f62012e7c3bb43476c20e0bd23b25ba0eb")
        message(FATAL_ERROR "Expected the miniaudio 0.11.26 header and LICENSE")
    endif()
    add_library(audio_miniaudio STATIC cmake/miniaudio.c)
    target_include_directories(audio_miniaudio SYSTEM PUBLIC "${MINIAUDIO_DIR}")
    target_compile_definitions(audio_miniaudio PUBLIC
        MA_NO_RESOURCE_MANAGER MA_NO_DECODING MA_NO_ENCODING MA_NO_GENERATION)
    if(UNIX)
        find_package(Threads REQUIRED)
        target_link_libraries(audio_miniaudio PUBLIC Threads::Threads ${CMAKE_DL_LIBS} m)
    endif()
endif()

if("draw" IN_LIST NATIVE_LIBRARIES)
    list(APPEND NATIVE_LIBRARIES textlayout)
    find_path(RESKIA_SOURCE_DIR capi/sk_canvas.h REQUIRED)
    find_library(RESKIA_LIBRARY NAMES reskia libreskia HINTS "${RESKIA_BUILD_DIR}" REQUIRED)
    add_library(reskia UNKNOWN IMPORTED)
    set_target_properties(reskia PROPERTIES IMPORTED_LOCATION "${RESKIA_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${RESKIA_SOURCE_DIR}")
endif()

# These projects use their own test switches when embedded.
if("imebridge" IN_LIST NATIVE_LIBRARIES)
    option(IME_BUILD_TESTS "Build input method tests" ${BUILD_TESTING})
endif()
if("uisurface" IN_LIST NATIVE_LIBRARIES)
    option(UISURFACE_BUILD_TESTS "Build surface tests" ${BUILD_TESTING})
endif()
if("accessibilitybridge" IN_LIST NATIVE_LIBRARIES)
    option(ACCESSIBILITYBRIDGE_BUILD_TESTS "Build accessibility tests" ${BUILD_TESTING})
endif()
if("pathwatch" IN_LIST NATIVE_LIBRARIES)
    option(PATHWATCH_BUILD_TESTS "Build path monitoring tests" ${BUILD_TESTING})
endif()

# Resolve the shared framework once for window and input targets.
if(APPLE AND "windowhost" IN_LIST NATIVE_LIBRARIES AND NOT TARGET libcocoa::libcocoa)
    find_package(libcocoa CONFIG REQUIRED)
endif()

# Add providers before consumers, regardless of the user's selection order.
foreach(name IN LISTS available)
    if(name IN_LIST NATIVE_LIBRARIES)
        add_subdirectory("libraries/lib${name}")
    endif()
endforeach()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

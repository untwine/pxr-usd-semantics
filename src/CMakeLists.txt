configure_file(
    pxr/usdSemantics/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdSemantics/pxr.h
    @ONLY
)

add_library(usdSemantics
    pxr/usdSemantics/labelsAPI.cpp
    pxr/usdSemantics/labelsQuery.cpp
    pxr/usdSemantics/tokens.cpp
)

target_include_directories(usdSemantics
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdSemantics PUBLIC cxx_std_17)

target_link_libraries(usdSemantics
    PUBLIC
        pxr::tf
        pxr::vt
        pxr::usd
)

if(NOT WIN32 AND NOT SKBUILD)
    set_target_properties(usdSemantics PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdSemantics
        PRIVATE
            pxr/usdSemantics/moduleDeps.cpp
    )

    target_link_libraries(usdSemantics
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdSemantics
        PRIVATE
            pxr/usdSemantics/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdSemantics PRIVATE /bigobj)
endif()

set_target_properties(usdSemantics
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdSemantics"
)

target_compile_definitions(usdSemantics
    PRIVATE
        USDSEMANTICS_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdSemantics
        MFB_PACKAGE_NAME=usdSemantics
        MFB_ALT_PACKAGE_NAME=usdSemantics
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdSemantics/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdSemantics/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdSemantics>")
configure_file(pxr/usdSemantics/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdSemantics>/usd/usdSemantics/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdSemantics POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdSemantics/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdSemantics>/usd/usdSemantics/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdSemantics>/usd/usdSemantics/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdSemantics/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdSemantics/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdSemantics"
)

target_sources(usdSemantics
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdSemantics/pxr.h
            pxr/usdSemantics/api.h
            pxr/usdSemantics/labelsAPI.h
            pxr/usdSemantics/labelsQuery.h
            pxr/usdSemantics/tokens.h
)

install(
    TARGETS usdSemantics EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-semantics-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-semantics
)

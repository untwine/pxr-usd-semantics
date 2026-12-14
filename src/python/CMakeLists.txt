add_library(pyUsdSemantics SHARED
    module.cpp
    wrapLabelsAPI.cpp
    wrapLabelsQuery.cpp
    wrapTokens.cpp
)

set_target_properties(pyUsdSemantics
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdSemantics
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdSemantics"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdSemantics"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdSemantics"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdSemantics
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdSemantics
    PUBLIC
        usdSemantics
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdSemantics_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdSemantics_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSemantics"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdSemantics_rpath "${_rpath_prefix}/${_pyUsdSemantics_libdir_rel}")
    endif()

    set_target_properties(pyUsdSemantics PROPERTIES
        INSTALL_RPATH "${_pyUsdSemantics_rpath}"
        INSTALL_RPATH_USE_LINK_PATH TRUE
    )
endif()

if(WIN32)
    set_target_properties(pyUsdSemantics PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdSemantics PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdSemantics PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdSemantics
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdSemantics
        MFB_PACKAGE_NAME=usdSemantics
        MFB_ALT_PACKAGE_NAME=usdSemantics
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdSemantics>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdSemantics EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSemantics
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSemantics
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSemantics
)

add_library(pyUsdSkel SHARED
    module.cpp
    wrapAnimMapper.cpp
    wrapAnimQuery.cpp
    wrapAnimation.cpp
    wrapBakeSkinning.cpp
    wrapBinding.cpp
    wrapBindingAPI.cpp
    wrapBlendShape.cpp
    wrapBlendShapeQuery.cpp
    wrapCache.cpp
    wrapInbetweenShape.cpp
    wrapRoot.cpp
    wrapSkeleton.cpp
    wrapSkeletonQuery.cpp
    wrapSkinningQuery.cpp
    wrapTokens.cpp
    wrapTopology.cpp
    wrapUtils.cpp
)

set_target_properties(pyUsdSkel
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdSkel
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdSkel"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdSkel"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdSkel"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdSkel
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdSkel
    PUBLIC
        usdSkel
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdSkel_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdSkel_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSkel"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdSkel_rpath "${_rpath_prefix}/${_pyUsdSkel_libdir_rel}")
    endif()

    set_target_properties(pyUsdSkel PROPERTIES INSTALL_RPATH "${_pyUsdSkel_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdSkel PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdSkel PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdSkel PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdSkel PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdSkel
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdSkel
        MFB_PACKAGE_NAME=usdSkel
        MFB_ALT_PACKAGE_NAME=usdSkel
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdSkel>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdSkel EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSkel
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSkel
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdSkel
)

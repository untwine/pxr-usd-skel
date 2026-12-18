configure_file(
    pxr/usdSkel/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdSkel/pxr.h
    @ONLY
)

add_library(usdSkel
    pxr/usdSkel/animMapper.cpp
    pxr/usdSkel/animQuery.cpp
    pxr/usdSkel/animQueryImpl.cpp
    pxr/usdSkel/animation.cpp
    pxr/usdSkel/bakeSkinning.cpp
    pxr/usdSkel/bindingAPI.cpp
    pxr/usdSkel/blendShape.cpp
    pxr/usdSkel/blendShapeQuery.cpp
    pxr/usdSkel/cache.cpp
    pxr/usdSkel/cacheImpl.cpp
    pxr/usdSkel/debugCodes.cpp
    pxr/usdSkel/inbetweenShape.cpp
    pxr/usdSkel/root.cpp
    pxr/usdSkel/skelDefinition.cpp
    pxr/usdSkel/skeleton.cpp
    pxr/usdSkel/skeletonQuery.cpp
    pxr/usdSkel/skinningQuery.cpp
    pxr/usdSkel/tokens.cpp
    pxr/usdSkel/topology.cpp
    pxr/usdSkel/utils.cpp
)

target_include_directories(usdSkel
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdSkel PUBLIC cxx_std_17)

target_link_libraries(usdSkel
    PUBLIC
        pxr::arch
        pxr::gf
        pxr::tf
        pxr::trace
        pxr::vt
        pxr::work
        pxr::sdf
        pxr::usd
        pxr::usdGeom
        TBB::tbb
)

if(SKBUILD AND APPLE)
    set_target_properties(usdSkel PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdSkel PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdSkel PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdSkel
        PRIVATE
            pxr/usdSkel/moduleDeps.cpp
    )

    target_link_libraries(usdSkel
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdSkel
        PRIVATE
            pxr/usdSkel/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdSkel PRIVATE /bigobj)
endif()

set_target_properties(usdSkel
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdSkel"
)

target_compile_definitions(usdSkel
    PRIVATE
        USDSKEL_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdSkel
        MFB_PACKAGE_NAME=usdSkel
        MFB_ALT_PACKAGE_NAME=usdSkel
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdSkel/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdSkel/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdSkel>")
configure_file(pxr/usdSkel/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdSkel>/usd/usdSkel/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdSkel POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdSkel/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdSkel>/usd/usdSkel/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdSkel>/usd/usdSkel/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdSkel/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdSkel/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdSkel"
)

target_sources(usdSkel
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdSkel/pxr.h
            pxr/usdSkel/api.h
            pxr/usdSkel/animMapper.h
            pxr/usdSkel/animQuery.h
            pxr/usdSkel/animation.h
            pxr/usdSkel/bakeSkinning.h
            pxr/usdSkel/binding.h
            pxr/usdSkel/bindingAPI.h
            pxr/usdSkel/blendShape.h
            pxr/usdSkel/blendShapeQuery.h
            pxr/usdSkel/cache.h
            pxr/usdSkel/debugCodes.h
            pxr/usdSkel/inbetweenShape.h
            pxr/usdSkel/root.h
            pxr/usdSkel/skeleton.h
            pxr/usdSkel/skeletonQuery.h
            pxr/usdSkel/skinningQuery.h
            pxr/usdSkel/tokens.h
            pxr/usdSkel/topology.h
            pxr/usdSkel/utils.h
)

install(
    TARGETS usdSkel EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-skel-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-skel
)

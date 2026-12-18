if (WIN32)
    # Patch CMake's 'add_test' to extend the DLL search path on Windows. Use the
    # target name associated with the test, if it is also a CMake target.

    macro(add_test)
        _add_test(${ARGV})

        cmake_parse_arguments("" "" "NAME" "" ${ARGV})
        if (TARGET ${_NAME})
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:${_NAME}>)
        else()
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:pyUsdSkel>)
        endif()
        set(DLL_DIRS
            ${DLL_DIRS}
            "${onetbb_LIB_DIRS_RELEASE}"
            "${onetbb_BIN_DIRS_RELEASE}"
        )
        set_tests_properties(${_NAME}
            PROPERTIES ENVIRONMENT
            "PATH=$<JOIN:$<SHELL_PATH:${DLL_DIRS}>,\;>")
    endmacro()
endif()

# Test scripts are laid out per configuration, mirroring upstream's installed
# 'tests' directory.
set(_testDir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")

set(PATH_SEP $<IF:$<BOOL:${WIN32}>,$<SEMICOLON>,:>)

set(_plugins
    "$<TARGET_FILE_DIR:usdSkel>/usd/usdSkel/resources/plugInfo_$<CONFIG>.json"
    "$<TARGET_FILE_DIR:pxr::sdf>/usd/sdf/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::usd>/usd/usd/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::usdGeom>/usd/usdGeom/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::ar>/usd/ar/resources/plugInfo.json"
)

set(_pythonPath
    "$<TARGET_FILE_DIR:pxr::pyTf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyGf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTrace>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTs>/../.."
    "$<TARGET_FILE_DIR:pxr::pyVt>/../.."
    "$<TARGET_FILE_DIR:pxr::pyWork>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPlug>/../.."
    "$<TARGET_FILE_DIR:pxr::pyAr>/../.."
    "$<TARGET_FILE_DIR:pxr::pyKind>/../.."
    "$<TARGET_FILE_DIR:pxr::pySdf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPcp>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsd>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsdGeom>/../.."
    "$<TARGET_FILE_DIR:pyUsdSkel>/../.."
)

list(JOIN _plugins "${PATH_SEP}" _plugins)
list(JOIN _pythonPath "${PATH_SEP}" _pythonPath)

set(testWrapper
    "${Python_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/testWrapper.py"
    "--env-var=PXR_PLUGINPATH_NAME=${_plugins}"
)

if(BUILD_PYTHON_BINDINGS)
    set(_scripts
        testUsdSkelAnimMapper.py
        testUsdSkelAnimQuery.py
        testUsdSkelBakeSkinning.py
        testUsdSkelBindingAPI.py
        testUsdSkelBlendShape.py
        testUsdSkelCache.py
        testUsdSkelRoot.py
        testUsdSkelSkeletonQuery.py
        testUsdSkelSkinningQuery.py
        testUsdSkelTopology.py
        testUsdSkelUtils.py
    )
    foreach(_script ${_scripts})
        file(GENERATE OUTPUT "${_testDir}/${_script}" INPUT "${_script}")
    endforeach()

    list(APPEND testWrapper
        "--env-var=PYTHONPATH=${_pythonPath}"
    )

    add_test(NAME testUsdSkelAnimMapper
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelAnimMapper.py"
    )

    add_test(NAME testUsdSkelAnimQuery
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelAnimQuery.py"
    )

    add_test(NAME testUsdSkelBakeSkinning
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelBakeSkinning.py"
            --testenv-dir=testUsdSkelBakeSkinning
            --diff-compare=blendshapes.baked.usda
            --diff-compare=blendshapesWithNormals.baked.usda
            --diff-compare=lbs.baked.usda
            --diff-compare=lbs.bakedInterval.usda
    )

    add_test(NAME testUsdSkelBindingAPI
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelBindingAPI.py"
    )

    add_test(NAME testUsdSkelBlendShape
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelBlendShape.py"
    )

    add_test(NAME testUsdSkelCache
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelCache.py"
            --testenv-dir=testUsdSkelCache
    )

    add_test(NAME testUsdSkelRoot
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelRoot.py"
            --testenv-dir=testUsdSkelRoot
            --diff-compare=root.computedExtents.usda
    )

    add_test(NAME testUsdSkelSkeletonQuery
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelSkeletonQuery.py"
    )

    add_test(NAME testUsdSkelSkinningQuery
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelSkinningQuery.py"
            --testenv-dir=testUsdSkelSkinningQuery
    )

    add_test(NAME testUsdSkelTopology
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelTopology.py"
    )

    add_test(NAME testUsdSkelUtils
        COMMAND ${testWrapper}
            "${_testDir}/testUsdSkelUtils.py"
    )
endif()

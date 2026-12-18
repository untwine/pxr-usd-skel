// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
////////////////////////////////////////////////////////////////////////

#include <pxr/usdSkel/pxr.h>
#include <pxr/tf/registryManager.h>
#include <pxr/tf/scriptModuleLoader.h>
#include <pxr/tf/token.h>

#include <vector>

USDSKEL_NAMESPACE_OPEN_SCOPE

TF_REGISTRY_FUNCTION(TfScriptModuleLoader) {
    // List of direct dependencies for this library.
    const std::vector<TfToken> reqs = {
        TfToken("arch"),
        TfToken("gf"),
        TfToken("tf"),
        TfToken("trace"),
        TfToken("vt"),
        TfToken("work"),
        TfToken("sdf"),
        TfToken("usd"),
        TfToken("usdGeom"),
        TfToken("boost-python")
    };
    TfScriptModuleLoader::GetInstance().
        RegisterLibrary(TfToken("usdSkel"), TfToken("pxr.UsdSkel"), reqs);
}

USDSKEL_NAMESPACE_CLOSE_SCOPE

//
// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdSkel/binding.h>

#include <pxr/tf/pyContainerConversions.h>
#include <pxr/tf/pyPtrHelpers.h>
#include <pxr/tf/pyResultConversions.h>
#include <pxr/tf/pyUtils.h>
#include <pxr/tf/wrapTypeHelpers.h>

#include <pxr/usd/pyConversions.h>

#include <pxr/usdSkel/cache.h>
#include <pxr/usdSkel/root.h>

#include <pxr/boost/python.hpp>


USDSKEL_NAMESPACE_USING_DIRECTIVE

using namespace pxr_boost::python;


namespace {


UsdSkelBinding*
_New(const UsdSkelSkeleton& skel, const pxr_boost::python::list& skinningQueries)
{
    const size_t numQueries = len(skinningQueries);
    VtArray<UsdSkelSkinningQuery> skinningQueriesArray(numQueries);
    for (size_t i = 0; i < numQueries; ++i) {
        skinningQueriesArray[i] =
            extract<const UsdSkelSkinningQuery&>(skinningQueries[i]);
    }
    return new UsdSkelBinding(skel, skinningQueriesArray);
}


} // namespace


void wrapUsdSkelBinding()
{
    using This = UsdSkelBinding;

    class_<This>("Binding", init<>())

        .def("__init__", make_constructor(&_New))

        .def("GetSkeleton", &This::GetSkeleton,
             return_value_policy<return_by_value>())

        .def("GetSkinningTargets", &This::GetSkinningTargets,
             return_value_policy<TfPySequenceToList>())
        ;
}

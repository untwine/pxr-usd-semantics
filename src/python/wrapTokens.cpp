//
// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
// GENERATED FILE.  DO NOT EDIT.
#include <pxr/boost/python/class.hpp>
#include <pxr/usdSemantics/tokens.h>

USDSEMANTICS_NAMESPACE_USING_DIRECTIVE

#define _ADD_TOKEN(cls, name) \
    cls.add_static_property(#name, +[]() { return UsdSemanticsTokens->name.GetString(); });

void wrapUsdSemanticsTokens()
{
    pxr_boost::python::class_<UsdSemanticsTokensType, pxr_boost::python::noncopyable>
        cls("Tokens", pxr_boost::python::no_init);
    _ADD_TOKEN(cls, semanticsLabels);
    _ADD_TOKEN(cls, semanticsLabels_MultipleApplyTemplate_);
    _ADD_TOKEN(cls, SemanticsLabelsAPI);
}

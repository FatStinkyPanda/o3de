/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

// Auto-generates override function declarations for getters and setters of specified parameters and overrides

// AZ_GFX_PARAM_FUNCTION_API: optional prefix of the generated declarations, e.g. a module's export macro. Empty
// unless the including class defines it before including this file; EndParams.inl undefines it.
#ifndef AZ_GFX_PARAM_FUNCTION_API
#define AZ_GFX_PARAM_FUNCTION_API
#endif

#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                  \
        AZ_GFX_PARAM_FUNCTION_API ValueType Get##Name() const override;                                                           \
        AZ_GFX_PARAM_FUNCTION_API void Set##Name(ValueType val) override;                                                         \

#define AZ_GFX_COMMON_OVERRIDE(ValueType, Name, MemberName, OverrideValueType)                          \
        AZ_GFX_PARAM_FUNCTION_API OverrideValueType Get##Name##Override() const override;                                         \
        AZ_GFX_PARAM_FUNCTION_API void Set##Name##Override(OverrideValueType val) override;                                       \

#include <Atom/Feature/ParamMacros/MapAllCommon.inl>

/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/Asset/AssetTypeInfoBus.h>

namespace LmbrCentral
{
    class UICanvasAssetTypeInfo
        : public AZ::AssetTypeInfoBus::Handler
    {
    public:

        AZ_CLASS_ALLOCATOR(UICanvasAssetTypeInfo, AZ::SystemAllocator);

        LMBRCENTRAL_API ~UICanvasAssetTypeInfo() override;

        //////////////////////////////////////////////////////////////////////////////////////////////
        // AZ::AssetTypeInfoBus::Handler
        LMBRCENTRAL_API AZ::Data::AssetType GetAssetType() const override;
        LMBRCENTRAL_API const char* GetAssetTypeDisplayName() const override;
        LMBRCENTRAL_API const char* GetGroup() const override;
        LMBRCENTRAL_API const char* GetBrowserIcon() const override;
        //////////////////////////////////////////////////////////////////////////////////////////////

        LMBRCENTRAL_API void Register();
        void Unregister();
    };
} // namespace LmbrCentral

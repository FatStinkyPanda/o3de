/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/Asset/AssetManager.h>
#include <AzCore/Asset/AssetTypeInfoBus.h>

namespace AZ
{
    class SerializeContext;
}

namespace ScriptCanvas
{
    /**
    * Manages Script Canvas graph assets.
    */
    class RuntimeAssetHandler
        : public AZ::Data::AssetHandler
        , protected AZ::AssetTypeInfoBus::MultiHandler
    {
    public:
        AZ_CLASS_ALLOCATOR(RuntimeAssetHandler, AZ::SystemAllocator);
        AZ_RTTI(RuntimeAssetHandler, "{560A330A-2905-4A43-952D-70E21F8CE16C}", AZ::Data::AssetHandler);

        SCRIPTCANVAS_API RuntimeAssetHandler(AZ::SerializeContext* context = nullptr);
        SCRIPTCANVAS_API ~RuntimeAssetHandler() override;
        
        // AZ::AssetTypeInfoBus
        SCRIPTCANVAS_API AZ::Data::AssetType GetAssetType() const override;
        SCRIPTCANVAS_API const char* GetAssetTypeDisplayName() const override;

        SCRIPTCANVAS_API const char* GetGroup() const override;
        SCRIPTCANVAS_API const char* GetBrowserIcon() const override;
        SCRIPTCANVAS_API AZ::Uuid GetComponentTypeId() const override;

        SCRIPTCANVAS_API void GetAssetTypeExtensions(AZStd::vector<AZStd::string>& extensions) override;

        SCRIPTCANVAS_API bool CanCreateComponent(const AZ::Data::AssetId& /*assetId*/) const override;
        ////

        // Called by the asset database to create a new asset. No loading should during this call
        SCRIPTCANVAS_API AZ::Data::AssetPtr CreateAsset(const AZ::Data::AssetId& id, const AZ::Data::AssetType& type) override;

        void InitAsset(const AZ::Data::Asset<AZ::Data::AssetData>& asset, bool loadStageSucceeded, bool isReload) override;

        // Called by the asset database to perform actual asset load.
        SCRIPTCANVAS_API AZ::Data::AssetHandler::LoadResult LoadAssetData(
            const AZ::Data::Asset<AZ::Data::AssetData>& asset,
            AZStd::shared_ptr<AZ::Data::AssetDataStream> stream,
            const AZ::Data::AssetFilterCB& assetLoadFilterCB) override;
        
        // Called by the asset database to perform actual asset save. Returns true if successful otherwise false (default - as we don't require support save).
        SCRIPTCANVAS_API bool SaveAssetData(const AZ::Data::Asset<AZ::Data::AssetData>& asset, AZ::IO::GenericStream* stream) override;

        // Called by the asset database when an asset should be deleted.
        SCRIPTCANVAS_API void DestroyAsset(AZ::Data::AssetPtr ptr) override;

        // Called by asset database on registration.
        SCRIPTCANVAS_API void GetHandledAssetTypes(AZStd::vector<AZ::Data::AssetType>& assetTypes) override;

        AZ::SerializeContext* GetSerializeContext() const;
        void SetSerializeContext(AZ::SerializeContext* context);

    protected:

        AZ::SerializeContext* m_serializeContext;
    };
}

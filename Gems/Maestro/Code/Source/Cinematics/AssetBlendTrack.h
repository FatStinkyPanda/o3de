/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <Maestro/MaestroAPI.h>

#include <IMovieSystem.h>
#include "AnimTrack.h"
#include <Maestro/Types/AssetBlendKey.h>
#include <Maestro/Types/AssetBlends.h>

namespace Maestro
{

    /** CAssetBlendTrack contains entity keys, when time reach event key, it fires script event or start animation etc...
     */
    class CAssetBlendTrack : public TAnimTrack<AZ::IAssetBlendKey>
    {
    public:
        AZ_CLASS_ALLOCATOR(CAssetBlendTrack, AZ::SystemAllocator);
        AZ_RTTI(CAssetBlendTrack, "{8F606315-A8D9-4267-A1DA-8E84097F40CD}", IAnimTrack);

        CAssetBlendTrack()
        {
        }

        //////////////////////////////////////////////////////////////////////////
        // Overrides of IAnimTrack.
        //////////////////////////////////////////////////////////////////////////
        MAESTRO_API bool Serialize(XmlNodeRef& xmlNode, bool bLoading, bool bLoadEmptyTracks) override;

        MAESTRO_API void GetKeyInfo(int keyIndex, const char*& description, float& duration) const override;
        MAESTRO_API void SerializeKey(AZ::IAssetBlendKey& key, XmlNodeRef& keyNode, bool bLoading) override;

        //! Gets the duration of an animation key. If it's a looped animation,
        //! a special consideration is required to compute the actual duration.
        float GetKeyDuration(int keyIndex) const;

        MAESTRO_API AnimValueType GetValueType() const override;
        MAESTRO_API void GetValue(float time, AssetBlends<AZ::Data::AssetData>& value) const override;
        MAESTRO_API void SetValue(float time, const AssetBlends<AZ::Data::AssetData>& value, bool bDefault = false) override;

        //////////////////////////////////////////////////////////////////////////
        MAESTRO_API void SetDefaultValue(const AssetBlends<AZ::Data::AssetData>& defaultValue);
        MAESTRO_API void SetDefaultValue(float time, const AssetBlends<AZ::Data::AssetData>& defaultValue);
        MAESTRO_API void GetDefaultValue(AssetBlends<AZ::Data::AssetData>& defaultValue) const;

        MAESTRO_API float GetEndTime() const;

        static void Reflect(AZ::ReflectContext* context);

    private:
        void SetKeysAtTime(float time, const AssetBlends<AZ::Data::AssetData>& value);
        void ClearKeys();
        void FilterBlends(
            const AssetBlends<AZ::Data::AssetData>& value, AssetBlends<AZ::Data::AssetData>& filteredValue) const;

        // Internal transient state, not serialized.
        AssetBlends<AZ::Data::AssetData> m_defaultValue;
    };

} // namespace Maestro

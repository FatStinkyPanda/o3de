/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <native/AssetProcessorAPI.h>

#include <AzCore/std/functional.h>
#include <QString>
#include <AssetManager/SourceAssetReference.h>

namespace AssetProcessor
{
    //! Identifies a queued job uniquely.  Not a case sensitive compare
    class QueueElementID
    {
    public:
        QueueElementID() = default;
        ASSETPROCESSOR_API QueueElementID(SourceAssetReference sourceAssetReference, QString platform, QString jobDescriptor);

        ASSETPROCESSOR_API SourceAssetReference GetSourceAssetReference() const;
        QString GetPlatform() const;
        QString GetJobDescriptor() const;
        ASSETPROCESSOR_API void SetSourceAssetReference(SourceAssetReference sourceAssetReference);
        ASSETPROCESSOR_API void SetPlatform(QString platform);
        ASSETPROCESSOR_API void SetJobDescriptor(QString jobDescriptor);
        ASSETPROCESSOR_API bool operator==(const QueueElementID& other) const;
        bool operator<(const QueueElementID& other) const;
        bool operator!=(const QueueElementID& other) const;

    protected:
        SourceAssetReference m_sourceAssetReference;
        QString m_platform;
        QString m_jobDescriptor;
    };
    ASSETPROCESSOR_API size_t qHash(const AssetProcessor::QueueElementID& key, uint seed = 0);
} // namespace AssetProcessor

namespace AZStd {
    // Implement the hash for QueueElementID, so it can be used as the key of AZStd::unordered_map
    template <>
    struct hash<AssetProcessor::QueueElementID>
    {
        inline size_t operator()(const AssetProcessor::QueueElementID& key) const
        {
            return AssetProcessor::qHash(key);
        }
    };
} // namespace AZStd

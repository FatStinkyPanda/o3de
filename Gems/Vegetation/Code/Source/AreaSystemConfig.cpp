/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */


#include <AreaSystemConfig.h>

#include <AzCore/RTTI/BehaviorContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzFramework/Translation/TranslationDef.h>

#include <cinttypes>

namespace Vegetation
{
    namespace AreaSystemUtil
    {
        static bool UpdateVersion([[maybe_unused]] AZ::SerializeContext& context, AZ::SerializeContext::DataElementNode& classElement)
        {
            if (classElement.GetVersion() < 4)
            {
                classElement.RemoveElementByName(AZ_CRC_CE("ThreadSleepTimeMs"));
            }
            return true;
        }
    }

    //////////////////////////////////////////////////////////////////////////
    // AreaSystemConfig

    // These limitations are somewhat arbitrary.  It's possible to select combinations of larger values than these that will work successfully.
    // However, these values are also large enough that going beyond them is extremely likely to cause problems.
    const int AreaSystemConfig::s_maxViewRectangleSize = 128;
    const int AreaSystemConfig::s_maxSectorDensity = 64;
    const int AreaSystemConfig::s_maxSectorSizeInMeters = 1024;
    const int64_t AreaSystemConfig::s_maxVegetationInstances = 2 * 1024 * 1024;
    const int AreaSystemConfig::s_maxInstancesPerMeter = 16;

    void AreaSystemConfig::Reflect(AZ::ReflectContext* context)
    {
        AZ::SerializeContext* serialize = azrtti_cast<AZ::SerializeContext*>(context);
        if (serialize)
        {
            serialize->Class<AreaSystemConfig, AZ::ComponentConfig>()
                ->Version(4, &AreaSystemUtil::UpdateVersion)
                ->Field("ViewRectangleSize", &AreaSystemConfig::m_viewRectangleSize)
                ->Field("SectorDensity", &AreaSystemConfig::m_sectorDensity)
                ->Field("SectorSizeInMeters", &AreaSystemConfig::m_sectorSizeInMeters)
                ->Field("ThreadProcessingIntervalMs", &AreaSystemConfig::m_threadProcessingIntervalMs)
                ->Field("SectorSearchPadding", &AreaSystemConfig::m_sectorSearchPadding)
                ->Field("SectorPointSnapMode", &AreaSystemConfig::m_sectorPointSnapMode)
            ;

            AZ::EditContext* edit = serialize->GetEditContext();
            if (edit)
            {
                edit->Class<AreaSystemConfig>(
                    QT_TRANSLATE_NOOP("Vegetation", "Vegetation Area System Config"), QT_TRANSLATE_NOOP("Vegetation", "Handles the placement and removal of vegetation instance based on the vegetation area component rules"))
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &AreaSystemConfig::m_viewRectangleSize, QT_TRANSLATE_NOOP("Vegetation", "View Area Grid Size"), QT_TRANSLATE_NOOP("Vegetation", "The number of sectors (per-side) of a managed grid in a scrolling view centered around the camera."))
                    ->Attribute(AZ::Edit::Attributes::ChangeValidate, &AreaSystemConfig::ValidateViewArea)
                    ->Attribute(AZ::Edit::Attributes::Min, 1)
                    ->Attribute(AZ::Edit::Attributes::Max, s_maxViewRectangleSize)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &AreaSystemConfig::m_sectorDensity, QT_TRANSLATE_NOOP("Vegetation", "Sector Point Density"), QT_TRANSLATE_NOOP("Vegetation", "The number of equally-spaced vegetation instance grid placement points (per-side) within a sector"))
                    ->Attribute(AZ::Edit::Attributes::ChangeValidate, &AreaSystemConfig::ValidateSectorDensity)
                    ->Attribute(AZ::Edit::Attributes::Min, 1)
                    ->Attribute(AZ::Edit::Attributes::Max, s_maxSectorDensity)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &AreaSystemConfig::m_sectorSizeInMeters, QT_TRANSLATE_NOOP("Vegetation", "Sector Size In Meters"), QT_TRANSLATE_NOOP("Vegetation", "The size in meters (per-side) of each sector."))
                    ->Attribute(AZ::Edit::Attributes::ChangeValidate, &AreaSystemConfig::ValidateSectorSize)
                    ->Attribute(AZ::Edit::Attributes::Min, 1)
                    ->Attribute(AZ::Edit::Attributes::Max, s_maxSectorSizeInMeters)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &AreaSystemConfig::m_threadProcessingIntervalMs, QT_TRANSLATE_NOOP("Vegetation", "Thread Processing Interval"), QT_TRANSLATE_NOOP("Vegetation", "The delay (in milliseconds) between processing queued thread tasks."))
                    ->Attribute(AZ::Edit::Attributes::Min, 0)
                    ->Attribute(AZ::Edit::Attributes::Max, 5000)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &AreaSystemConfig::m_sectorSearchPadding, QT_TRANSLATE_NOOP("Vegetation", "Sector Search Padding"), QT_TRANSLATE_NOOP("Vegetation", "Increases the search radius for surrounding sectors when enumerating instances."))
                    ->Attribute(AZ::Edit::Attributes::Min, 0)
                    ->Attribute(AZ::Edit::Attributes::Max, 2)
                    ->DataElement(AZ::Edit::UIHandlers::ComboBox, &AreaSystemConfig::m_sectorPointSnapMode, QT_TRANSLATE_NOOP("Vegetation", "Sector Point Snap Mode"), QT_TRANSLATE_NOOP("Vegetation", "Controls whether vegetation placement points are located at the corner or the center of the cell."))
                    ->EnumAttribute(SnapMode::Corner, QT_TRANSLATE_NOOP("Vegetation", "Corner"))
                    ->EnumAttribute(SnapMode::Center, QT_TRANSLATE_NOOP("Vegetation", "Center"))
                ;
            }
        }

        if (auto behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->Class<AreaSystemConfig>()
                ->Attribute(AZ::Script::Attributes::Category, "Vegetation")
                ->Constructor()
                ->Property("viewRectangleSize", BehaviorValueProperty(&AreaSystemConfig::m_viewRectangleSize))
                ->Property("sectorDensity", BehaviorValueProperty(&AreaSystemConfig::m_sectorDensity))
                ->Property("sectorSizeInMeters", BehaviorValueProperty(&AreaSystemConfig::m_sectorSizeInMeters))
                ->Property("threadProcessingIntervalMs", BehaviorValueProperty(&AreaSystemConfig::m_threadProcessingIntervalMs))
                ->Property("sectorPointSnapMode",
                [](AreaSystemConfig* config) { return static_cast<AZ::u8>(config->m_sectorPointSnapMode); },
                [](AreaSystemConfig* config, const AZ::u8& i) { config->m_sectorPointSnapMode = static_cast<SnapMode>(i); })
            ;
        }
    }

    AZ::Outcome<void, AZStd::string> AreaSystemConfig::ValidateViewArea(void* newValue, const AZ::Uuid& valueType)
    {
        if (azrtti_typeid<int>() != valueType)
        {
            AZ_Assert(false, "Unexpected value type");
            return AZ::Failure(AZStd::string("Unexpectedly received a non-int type for the View Area Grid Size!"));
        }

        int viewRectangleSize = *static_cast<int*>(newValue);
        const int instancesPerSector = m_sectorDensity * m_sectorDensity;
        const int totalSectors = viewRectangleSize * viewRectangleSize;

        int64_t totalInstances = instancesPerSector * totalSectors;

        if (totalInstances > s_maxVegetationInstances)
        {
            return AZ::Failure(
                AZStd::string::format("The combination of View Area Grid Size and Sector Point Density will create %" PRId64 " instances.  Only a max of %" PRId64 " instances is allowed.",
                totalInstances, s_maxVegetationInstances));
        }

        return AZ::Success();
    }

    AZ::Outcome<void, AZStd::string> AreaSystemConfig::ValidateSectorDensity(void* newValue, const AZ::Uuid& valueType)
    {
        if (azrtti_typeid<int>() != valueType)
        {
            AZ_Assert(false, "Unexpected value type");
            return AZ::Failure(AZStd::string("Unexpectedly received a non-int type for the Sector Point Density!"));
        }

        int sectorDensity = *static_cast<int*>(newValue);
        const int instancesPerSector = sectorDensity * sectorDensity;
        const int totalSectors = m_viewRectangleSize * m_viewRectangleSize;

        int64_t totalInstances = instancesPerSector * totalSectors;

        if (totalInstances >= s_maxVegetationInstances)
        {
            return AZ::Failure(
                AZStd::string::format("The combination of View Area Grid Size and Sector Point Density will create %" PRId64 " instances.  Only a max of %" PRId64 " instances is allowed.",
                totalInstances, s_maxVegetationInstances));
        }

        const float instancesPerMeter = static_cast<float>(sectorDensity) / static_cast<float>(m_sectorSizeInMeters);
        if (instancesPerMeter > s_maxInstancesPerMeter)
        {
            return AZ::Failure(AZStd::string::format("The combination of Sector Point Density and Sector Size in Meters will create %.1f instances per meter.  Only a max of %d instances per meter is allowed.",
                instancesPerMeter, s_maxInstancesPerMeter));
        }

        return AZ::Success();
    }

    AZ::Outcome<void, AZStd::string> AreaSystemConfig::ValidateSectorSize(void* newValue, const AZ::Uuid& valueType)
    {
        if (azrtti_typeid<int>() != valueType)
        {
            AZ_Assert(false, "Unexpected value type");
            return AZ::Failure(AZStd::string("Unexpectedly received a non-int type for the Sector Size In Meters!"));
        }

        int sectorSizeInMeters = *static_cast<int*>(newValue);

        const float instancesPerMeter = static_cast<float>(m_sectorDensity) / static_cast<float>(sectorSizeInMeters);
        if (instancesPerMeter > s_maxInstancesPerMeter)
        {
            return AZ::Failure(AZStd::string::format("The combination of Sector Point Density and Sector Size in Meters will create %.1f instances per meter.  Only a max of %d instances per meter is allowed.",
                instancesPerMeter, s_maxInstancesPerMeter));
        }

        return AZ::Success();
    }
} // namespace Vegetation

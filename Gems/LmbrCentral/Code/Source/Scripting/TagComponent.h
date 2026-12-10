/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/std/containers/vector.h>
#include <AzCore/Component/Component.h>
#include <LmbrCentral/Scripting/TagComponentBus.h>


namespace LmbrCentral
{
    class EditorTagComponent;
    /**
     * Tag Component
     * Simple component that tags an entity with a list of filters or descriptors
     */
    class TagComponent
        : public AZ::Component
        , public TagGlobalRequestBus::MultiHandler
        , public TagComponentRequestBus::Handler
    {
    public:
        AZ_COMPONENT(TagComponent, "{0F16A377-EAA0-47D2-8472-9EAAA680B169}");

        ~TagComponent() override = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        //////////////////////////////////////////////////////////////////////////

    private:
        //////////////////////////////////////////////////////////////////////////
        /// EditorTagComponent will call this
        friend EditorTagComponent;
        LMBRCENTRAL_API void EditorSetTags(Tags&& editorTagList);

        //////////////////////////////////////////////////////////////////////////
        // TagGlobalRequestBus::MultiHandler
        const AZ::EntityId RequestTaggedEntities() override { return GetEntityId(); }

        //////////////////////////////////////////////////////////////////////////
        // TagComponentRequestBusRequestBus::Handler
        LMBRCENTRAL_API bool HasTag(const Tag&) override;
        LMBRCENTRAL_API void AddTag(const Tag&) override;
        LMBRCENTRAL_API void AddTags(const Tags&) override;
        LMBRCENTRAL_API void RemoveTag(const Tag&) override;
        LMBRCENTRAL_API void RemoveTags(const Tags&) override;
        const Tags& GetTags() override { return m_tags; }

        //////////////////////////////////////////////////////////////////////////
        // Component descriptor

        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
        {
            provided.push_back(AZ_CRC_CE("TagService"));
        }

        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
        {
            incompatible.push_back(AZ_CRC_CE("TagService"));
        }


        Tags m_tags = Tags();
    };
} // namespace LmbrCentral

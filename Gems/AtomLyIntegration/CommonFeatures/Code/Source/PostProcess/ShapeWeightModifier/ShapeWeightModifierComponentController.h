/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TransformBus.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/ShapeWeightModifier/ShapeWeightModifierComponentConfig.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/PostFxWeightRequestBus.h>

namespace AZ
{
    namespace Render
    {
        class ShapeWeightModifierComponentController final
            : public PostFxWeightRequestBus::Handler
        {
        public:
            friend class EditorShapeWeightModifierComponent;

            AZ_TYPE_INFO(AZ::Render::ShapeWeightModifierComponentController, "{5EF82EB8-8A7F-4B6C-BD40-8BABA1ABE0E5}");
            static void Reflect(AZ::ReflectContext* context);

            ShapeWeightModifierComponentController() = default;
            COMMONFEATURESATOM_API ShapeWeightModifierComponentController(const ShapeWeightModifierComponentConfig& config);

            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const ShapeWeightModifierComponentConfig& config);
            const ShapeWeightModifierComponentConfig& GetConfiguration() const { return m_configuration; }

            //! PostFxWeightRequestBus::Handler Override
            COMMONFEATURESATOM_API virtual float GetWeightAtPosition(const AZ::Vector3& influencerPosition) const override;
        private:
            float GetRatio(float maxRange, float minRange, float distance) const;
            AZ_DISABLE_COPY(ShapeWeightModifierComponentController);

            ShapeWeightModifierComponentConfig m_configuration;
            EntityId m_entityId;
        };
    }
}

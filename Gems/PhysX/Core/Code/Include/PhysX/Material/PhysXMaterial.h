/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <PhysX/PhysXAPI.h>

#include <AzCore/Asset/AssetCommon.h>
#include <AzCore/std/smart_ptr/enable_shared_from_this.h>
#include <AzCore/Math/Color.h>

#include <AzFramework/Physics/Material/PhysicsMaterial.h>
#include <AzFramework/Physics/Material/PhysicsMaterialAsset.h>

#include <PxPhysicsAPI.h>

namespace Physics
{
    class MaterialSlots;
};

namespace PhysX
{
    //! Enumeration that determines how two materials properties are combined when
    //! processing collisions.
    enum class CombineMode : AZ::u8
    {
        Average,
        Minimum,
        Maximum,
        Multiply
    };

    namespace MaterialConstants
    {
        inline constexpr AZStd::string_view MaterialAssetType = "PhysX";
        inline constexpr AZ::u32 MaterialAssetVersion = 2;

        inline constexpr AZStd::string_view DynamicFrictionName = "DynamicFriction";
        inline constexpr AZStd::string_view StaticFrictionName = "StaticFriction";
        inline constexpr AZStd::string_view RestitutionName = "Restitution";
        inline constexpr AZStd::string_view DensityName = "Density";
        inline constexpr AZStd::string_view RestitutionCombineModeName = "RestitutionCombineMode";
        inline constexpr AZStd::string_view FrictionCombineModeName = "FrictionCombineMode";
        inline constexpr AZStd::string_view CompliantContactModeEnabledName = "CompliantContactModeEnabled";
        inline constexpr AZStd::string_view CompliantContactModeDampingName = "CompliantContactModeDamping";
        inline constexpr AZStd::string_view CompliantContactModeStiffnessName = "CompliantContactModeStiffness";
        inline constexpr AZStd::string_view DebugColorName = "DebugColor";

        inline constexpr float MinDensityLimit = 0.01f; //!< Minimum possible value of density.
        inline constexpr float MaxDensityLimit = 100000.0f; //!< Maximum possible value of density.
    }

    //! Runtime PhysX material instance.
    //! It handles the reloading of its data if the material asset it
    //! was created from is modified.
    //! It also provides functions to create PhysX materials.
    class Material
        : public Physics::Material
        , public AZStd::enable_shared_from_this<Material>
        , protected AZ::Data::AssetBus::Handler
    {
    public:
        AZ_CLASS_ALLOCATOR(Material, AZ::SystemAllocator);
        AZ_RTTI(PhysX::Material, "{57A9681F-4025-4D66-891B-80CBC78BDEB9}", Physics::Material);

        //! Function to create a material instance from an asset.
        //! The material id will be constructed from the asset id.
        //! If the material id is found in the manager it returns the existing material instance.
        //! @param materialAsset Material asset to create the material instance from.
        //! @return Material instance created or found. It can return nullptr if the creation failed or if the asset passed is invalid.
        PHYSX5_API static AZStd::shared_ptr<Material> FindOrCreateMaterial(const AZ::Data::Asset<Physics::MaterialAsset>& materialAsset);

        //! Function to create material instances from material slots.
        //! The material ids will be constructed from the asset ids of the assets assigned to the slots.
        //! It will always return a valid list of materials, the slots with invalid or no assets will have
        //! the default material instance.
        //! @param materialSlots Material slots with the list of material assets to create the material instances from.
        //! @return List of material instances created. It will always return a valid list.
        PHYSX5_API static AZStd::vector<AZStd::shared_ptr<Material>> FindOrCreateMaterials(const Physics::MaterialSlots& materialSlots);

        //! Function to create a material instance from an asset.
        //! A random material will be used. This function is useful to create several instances from the same asset.
        //! @param materialAsset Material asset to create the material instance from.
        //! @return Material instance created. It can return nullptr if the creation failed or if the asset passed is invalid.
        PHYSX5_API static AZStd::shared_ptr<Material> CreateMaterialWithRandomId(const AZ::Data::Asset<Physics::MaterialAsset>& materialAsset);

        ~Material() override;

        // Physics::Material overrides ...
        Physics::MaterialPropertyValue GetProperty(AZStd::string_view propertyName) const override;
        void SetProperty(AZStd::string_view propertyName, Physics::MaterialPropertyValue value) override;

        PHYSX5_API float GetDynamicFriction() const;
        PHYSX5_API void SetDynamicFriction(float dynamicFriction);

        PHYSX5_API float GetStaticFriction() const;
        PHYSX5_API void SetStaticFriction(float staticFriction);

        PHYSX5_API float GetRestitution() const;
        PHYSX5_API void SetRestitution(float restitution);

        PHYSX5_API CombineMode GetFrictionCombineMode() const;
        PHYSX5_API void SetFrictionCombineMode(CombineMode mode);

        PHYSX5_API CombineMode GetRestitutionCombineMode() const;
        PHYSX5_API void SetRestitutionCombineMode(CombineMode mode);

        PHYSX5_API float GetDensity() const;
        PHYSX5_API void SetDensity(float density);

        PHYSX5_API bool IsCompliantContactModeEnabled() const;
        PHYSX5_API void EnableCompliantContactMode(bool enabled);

        PHYSX5_API float GetCompliantContactModeDamping() const;
        PHYSX5_API void SetCompliantContactModeDamping(float damping);

        PHYSX5_API float GetCompliantContactModeStiffness() const;
        PHYSX5_API void SetCompliantContactModeStiffness(float stiffness);

        PHYSX5_API const AZ::Color& GetDebugColor() const;
        PHYSX5_API void SetDebugColor(const AZ::Color& debugColor);

        PHYSX5_API const physx::PxMaterial* GetPxMaterial() const;

    protected:
        // AssetBus overrides...
        void OnAssetReady(AZ::Data::Asset<AZ::Data::AssetData> asset) override;
        void OnAssetReloaded(AZ::Data::Asset<AZ::Data::AssetData> asset) override;

    private:
        friend class MaterialManager;

        Material(
            const Physics::MaterialId& id,
            const AZ::Data::Asset<Physics::MaterialAsset>& materialAsset);

        using PxMaterialUniquePtr = AZStd::unique_ptr<physx::PxMaterial, AZStd::function<void(physx::PxMaterial*)>>;

        PxMaterialUniquePtr m_pxMaterial;
        float m_restitution = 0.5f;
        float m_compliantContactModeDamping = 1.0f;
        float m_compliantContactModeStiffness = 1.0f;
        float m_density = 1000.0f;
        AZ::Color m_debugColor = AZ::Colors::White;
    };
} // namespace PhysX

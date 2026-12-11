/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <PhysX/PhysXEditorAPI.h>

#include <AzCore/Component/TransformBus.h>
#include <AzCore/Component/NonUniformScaleBus.h>
#include <AzCore/Math/Quaternion.h>

#include <AzFramework/Physics/Common/PhysicsEvents.h>
#include <AzFramework/Physics/Components/SimulatedBodyComponentBus.h>
#include <AzFramework/Physics/ShapeConfiguration.h>
#include <AzFramework/Visibility/BoundsBus.h>

#include <AzToolsFramework/API/ComponentEntitySelectionBus.h>
#include <AzToolsFramework/ComponentMode/ComponentModeDelegate.h>
#include <AzToolsFramework/Manipulators/BoxManipulatorRequestBus.h>
#include <AzToolsFramework/Manipulators/ShapeManipulatorRequestBus.h>
#include <AzToolsFramework/ToolsComponents/EditorComponentBase.h>

#include <PhysX/ColliderShapeBus.h>
#include <PhysX/EditorColliderComponentRequestBus.h>

#include <Editor/DebugDraw.h>

namespace AzPhysics
{
    class SceneInterface;
    struct SimulatedBody;
}

namespace PhysX
{
    //! Legacy edit context wrapper for the physics asset and asset specific parameters in the shape configuration.
    //!
    //! O3DE_DEPRECATION_NOTICE(GHI-14718)
    //! Physics asset shape is now handled by EditorMeshColliderComponent.
    //! This class is only used to keep the serialization data intact inside
    //! EditorColliderComponent so it can be converted to EditorMeshColliderComponent
    //! when running the console command 'ed_physxUpdatePrefabsWithColliderComponents'.
    struct LegacyEditorProxyAssetShapeConfig
    {
        AZ_CLASS_ALLOCATOR(LegacyEditorProxyAssetShapeConfig, AZ::SystemAllocator);
        AZ_TYPE_INFO(LegacyEditorProxyAssetShapeConfig, "{C1B46450-C2A3-4115-A2FB-E5FF3BAAAD15}");
        static void Reflect(AZ::ReflectContext* context);

        AZ::Data::Asset<Pipeline::MeshAsset> m_pxAsset{ AZ::Data::AssetLoadBehavior::QueueLoad };
        Physics::PhysicsAssetShapeConfiguration m_configuration;
    };

    //! Edit context wrapper for cylinder specific parameters and cached geometry.
    struct EditorProxyCylinderShapeConfig
    {
        AZ_CLASS_ALLOCATOR(EditorProxyCylinderShapeConfig, AZ::SystemAllocator);
        AZ_TYPE_INFO(EditorProxyCylinderShapeConfig, "{2394B3D0-E7A1-4B66-8C42-0FFDC1FCAA26}");
        static void Reflect(AZ::ReflectContext* context);

        //! Cylinder specific parameters.
        AZ::u8 m_subdivisionCount = Physics::ShapeConstants::DefaultCylinderSubdivisionCount;
        float m_height = Physics::ShapeConstants::DefaultCylinderHeight;
        float m_radius = Physics::ShapeConstants::DefaultCylinderRadius;

        //! Configuration stores the convex geometry for the cylinder and shape scale.
        Physics::CookedMeshShapeConfiguration m_configuration;
    };

    //! Proxy container for only displaying a specific shape configuration depending on the shapeType selected.
    struct EditorProxyShapeConfig
    {
        AZ_CLASS_ALLOCATOR(EditorProxyShapeConfig, AZ::SystemAllocator);
        AZ_TYPE_INFO(EditorProxyShapeConfig, "{531FB42A-42A9-4234-89BA-FD349EF83D0C}");
        static void Reflect(AZ::ReflectContext* context);

        EditorProxyShapeConfig() = default;
        EditorProxyShapeConfig(const Physics::ShapeConfiguration& shapeConfiguration);

        // O3DE_DEPRECATION_NOTICE(GHI-14718)
        // Initial value for m_shapeType needs to remain PhysicsAsset
        // to support command to convert EditorColliderComponent to
        // EditorMeshColliderComponent. This is because prefabs do not
        // store in JSON the default values and therefore the converter
        // would lose the ability to know if the type was PhysX Asset
        // before to convert the component to a Editor Mesh Collider.
        // The initial value can be changed to Box when GHI-14718 deprecation
        // task is done.
        Physics::ShapeType m_shapeType = Physics::ShapeType::PhysicsAsset;
        Physics::SphereShapeConfiguration m_sphere;
        Physics::BoxShapeConfiguration m_box;
        Physics::CapsuleShapeConfiguration m_capsule;
        EditorProxyCylinderShapeConfig m_cylinder;
        LegacyEditorProxyAssetShapeConfig m_legacyPhysicsAsset; // O3DE_DEPRECATION_NOTICE(GHI-14718)
        bool m_hasNonUniformScale = false; //!< Whether there is a non-uniform scale component on this entity.
        AZ::u8 m_subdivisionLevel = 4; //!< The level of subdivision if a primitive shape is replaced with a convex mesh due to scaling.
        Physics::CookedMeshShapeConfiguration m_cookedMesh;

        bool IsSphereConfig() const;
        bool IsBoxConfig() const;
        bool IsCapsuleConfig() const;
        bool IsCylinderConfig() const;
        Physics::ShapeConfiguration& GetCurrent();
        const Physics::ShapeConfiguration& GetCurrent() const;

        AZStd::shared_ptr<Physics::ShapeConfiguration> CloneCurrent() const;

        bool IsNonUniformlyScaledPrimitive() const;

    private:
        bool ShowingSubdivisionLevel() const;
        AZ::u32 OnShapeTypeChanged();
        AZ::u32 OnConfigurationChanged();

        Physics::ShapeType m_lastShapeType = Physics::ShapeType::Box;
    };

    //! Editor PhysX Primitive Collider Component.
    class EditorColliderComponent
        : public AzToolsFramework::Components::EditorComponentBase
        , public AzToolsFramework::EditorComponentSelectionRequestsBus::Handler
        , protected DebugDraw::DisplayCallback
        , protected AzToolsFramework::EntitySelectionEvents::Bus::Handler
        , private AzToolsFramework::BoxManipulatorRequestBus::Handler
        , private AzToolsFramework::ShapeManipulatorRequestBus::Handler
        , private AZ::TransformNotificationBus::Handler
        , private PhysX::ColliderShapeRequestBus::Handler
        , private PhysX::EditorColliderComponentRequestBus::Handler
        , private PhysX::EditorPrimitiveColliderComponentRequestBus::Handler
        , private AzPhysics::SimulatedBodyComponentRequestsBus::Handler
        , public AzFramework::BoundsRequestBus::Handler
    {
    public:
        AZ_EDITOR_COMPONENT(EditorColliderComponent, "{FD429282-A075-4966-857F-D0BBF186CFE6}");

        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        EditorColliderComponent() = default;
        PHYSX5_EDITOR_API EditorColliderComponent(
            const Physics::ColliderConfiguration& colliderConfiguration,
            const Physics::ShapeConfiguration& shapeConfiguration);

        const EditorProxyShapeConfig& GetShapeConfiguration() const;
        const Physics::ColliderConfiguration& GetColliderConfiguration() const;
        Physics::ColliderConfiguration GetColliderConfigurationScaled() const;
        Physics::ColliderConfiguration GetColliderConfigurationNoOffset() const;

        bool IsDebugDrawDisplayFlagEnabled() const;

        // BoundsRequestBus overrides ...
        PHYSX5_EDITOR_API AZ::Aabb GetWorldBounds() const override;
        PHYSX5_EDITOR_API AZ::Aabb GetLocalBounds() const override;

        // EditorComponentSelectionRequestsBus overrides ...
        PHYSX5_EDITOR_API AZ::Aabb GetEditorSelectionBoundsViewport(const AzFramework::ViewportInfo& viewportInfo) override;
        PHYSX5_EDITOR_API bool EditorSelectionIntersectRayViewport(
            const AzFramework::ViewportInfo& viewportInfo, const AZ::Vector3& src, const AZ::Vector3& dir, float& distance) override;
        PHYSX5_EDITOR_API bool SupportsEditorRayIntersect() override;

        PHYSX5_EDITOR_API void BuildGameEntity(AZ::Entity* gameEntity) override;

    private:
        AZ_DISABLE_COPY_MOVE(EditorColliderComponent);

        // AZ::Component overrides ...
        PHYSX5_EDITOR_API void Init() override;
        PHYSX5_EDITOR_API void Activate() override;
        PHYSX5_EDITOR_API void Deactivate() override;

        void UpdateShapeConfiguration();

        // AzToolsFramework::EntitySelectionEvents overrides ...
        PHYSX5_EDITOR_API void OnSelected() override;
        PHYSX5_EDITOR_API void OnDeselected() override;

        // DisplayCallback overrides ...
        PHYSX5_EDITOR_API void Display(const AzFramework::ViewportInfo& viewportInfo,
            AzFramework::DebugDisplayRequests& debugDisplay) const override;

        void DisplayCylinderCollider(AzFramework::DebugDisplayRequests& debugDisplay) const;
        void DisplayUnscaledPrimitiveCollider(AzFramework::DebugDisplayRequests& debugDisplay) const;
        void DisplayScaledPrimitiveCollider(AzFramework::DebugDisplayRequests& debugDisplay) const;

        // TransformBus overrides ...
        PHYSX5_EDITOR_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

        // non-uniform scale handling
        void OnNonUniformScaleChanged(const AZ::Vector3& nonUniformScale);

        // AzToolsFramework::BoxManipulatorRequestBus overrides ...
        PHYSX5_EDITOR_API AZ::Vector3 GetDimensions() const override;
        PHYSX5_EDITOR_API void SetDimensions(const AZ::Vector3& dimensions) override;
        PHYSX5_EDITOR_API AZ::Transform GetCurrentLocalTransform() const override;

        // AzToolsFramework::ShapeManipulatorRequestBus overrides ...
        PHYSX5_EDITOR_API AZ::Vector3 GetTranslationOffset() const override;
        PHYSX5_EDITOR_API void SetTranslationOffset(const AZ::Vector3& translationOffset) override;
        PHYSX5_EDITOR_API AZ::Transform GetManipulatorSpace() const override;
        PHYSX5_EDITOR_API AZ::Quaternion GetRotationOffset() const override;

        // PhysX::ColliderShapeBus overrides ...
        PHYSX5_EDITOR_API AZ::Aabb GetColliderShapeAabb() override;
        PHYSX5_EDITOR_API bool IsTrigger() override;

        // PhysX::EditorColliderComponentRequestBus overrides ...
        PHYSX5_EDITOR_API void SetColliderOffset(const AZ::Vector3& offset) override;
        PHYSX5_EDITOR_API AZ::Vector3 GetColliderOffset() const override;
        PHYSX5_EDITOR_API void SetColliderRotation(const AZ::Quaternion& rotation) override;
        PHYSX5_EDITOR_API AZ::Quaternion GetColliderRotation() const override;
        PHYSX5_EDITOR_API AZ::Transform GetColliderWorldTransform() const override;
        PHYSX5_EDITOR_API Physics::ShapeType GetShapeType() const override;
        
        // PhysX::EditorPrimitiveColliderComponentRequestBus overrides ...
        PHYSX5_EDITOR_API void SetShapeType(Physics::ShapeType shapeType) override;
        PHYSX5_EDITOR_API void SetBoxDimensions(const AZ::Vector3& dimensions) override;
        PHYSX5_EDITOR_API AZ::Vector3 GetBoxDimensions() const override;
        PHYSX5_EDITOR_API void SetSphereRadius(float radius) override;
        PHYSX5_EDITOR_API float GetSphereRadius() const override;
        PHYSX5_EDITOR_API void SetCapsuleRadius(float radius) override;
        PHYSX5_EDITOR_API float GetCapsuleRadius() const override;
        PHYSX5_EDITOR_API void SetCapsuleHeight(float height) override;
        PHYSX5_EDITOR_API float GetCapsuleHeight() const override;
        PHYSX5_EDITOR_API void SetCylinderRadius(float radius) override;
        PHYSX5_EDITOR_API float GetCylinderRadius() const override;
        PHYSX5_EDITOR_API void SetCylinderHeight(float height) override;
        PHYSX5_EDITOR_API float GetCylinderHeight() const override;
        PHYSX5_EDITOR_API void SetCylinderSubdivisionCount(AZ::u8 subdivisionCount) override;
        PHYSX5_EDITOR_API AZ::u8 GetCylinderSubdivisionCount() const override;

        AZ::Transform GetColliderLocalTransform() const;

        AZ::u32 OnConfigurationChanged();
        void UpdateShapeConfigurationScale();

        // AzPhysics::SimulatedBodyComponentRequestsBus::Handler overrides ...
        PHYSX5_EDITOR_API void EnablePhysics() override;
        PHYSX5_EDITOR_API void DisablePhysics() override;
        PHYSX5_EDITOR_API bool IsPhysicsEnabled() const override;
        PHYSX5_EDITOR_API AZ::Aabb GetAabb() const override;
        PHYSX5_EDITOR_API AzPhysics::SimulatedBody* GetSimulatedBody() override;
        PHYSX5_EDITOR_API AzPhysics::SimulatedBodyHandle GetSimulatedBodyHandle() const override;
        PHYSX5_EDITOR_API AzPhysics::SceneQueryHit RayCast(const AzPhysics::RayCastRequest& request) override;

        // Cylinder collider
        void UpdateCylinderCookedMesh();

        void UpdateCollider();
        void CreateStaticEditorCollider();

        void BuildDebugDrawMesh() const;

        EditorProxyShapeConfig m_proxyShapeConfiguration;
        Physics::ColliderConfiguration m_configuration;

        using ComponentModeDelegate = AzToolsFramework::ComponentModeFramework::ComponentModeDelegate;
        ComponentModeDelegate m_componentModeDelegate; //!< Responsible for detecting ComponentMode activation
                                                       //!< and creating a concrete ComponentMode.

        AzPhysics::SceneInterface* m_sceneInterface = nullptr;
        AzPhysics::SceneHandle m_editorSceneHandle = AzPhysics::InvalidSceneHandle;
        AzPhysics::SimulatedBodyHandle m_editorBodyHandle = AzPhysics::InvalidSimulatedBodyHandle;

        DebugDraw::Collider m_colliderDebugDraw;

        AzPhysics::SystemEvents::OnConfigurationChangedEvent::Handler m_physXConfigChangedHandler;
        AZ::Transform m_cachedWorldTransform;

        AZ::NonUniformScaleChangedEvent::Handler m_nonUniformScaleChangedHandler; //!< Responds to changes in non-uniform scale.
        bool m_hasNonUniformScale = false; //!< Whether there is a non-uniform scale component on this entity.
        AZ::Vector3 m_cachedNonUniformScale = AZ::Vector3::CreateOne(); //!< Caches the current non-uniform scale.
        mutable AZStd::optional<Physics::CookedMeshShapeConfiguration> m_scaledPrimitive; //!< Approximation for non-uniformly scaled primitive.
        AZ::Aabb m_cachedAabb = AZ::Aabb::CreateNull(); //!< Cache the Aabb to avoid recalculating it.
        bool m_cachedAabbDirty = true; //!< Track whether the cached Aabb needs to be recomputed.
    };

} // namespace PhysX

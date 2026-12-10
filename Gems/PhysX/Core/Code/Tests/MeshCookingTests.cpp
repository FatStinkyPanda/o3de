/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Source/Pipeline/MeshExporter.h>
#include <Source/Pipeline/MeshGroup.h>
#include <Tests/EditorTestUtilities.h>

namespace PhysXEditorTests
{
    using MeshCookingFixture = PhysXEditorFixture;

    // Mesh cooking (the asset pipeline's MeshExporter) runs the PhysX SDK's cooking library from the editor module and
    // validates the cooked data with the SDK's PxPhysics. Both must use the SDK instance the PhysX system created.
    TEST_F(MeshCookingFixture, CookPhysXMesh_TriangleMeshCube_CooksAndValidates)
    {
        // a closed unit cube: 8 vertices, 12 triangles, outward winding
        const AZStd::vector<AZ::Vector3> vertices = {
            AZ::Vector3(0.0f, 0.0f, 0.0f), AZ::Vector3(1.0f, 0.0f, 0.0f), AZ::Vector3(1.0f, 1.0f, 0.0f), AZ::Vector3(0.0f, 1.0f, 0.0f),
            AZ::Vector3(0.0f, 0.0f, 1.0f), AZ::Vector3(1.0f, 0.0f, 1.0f), AZ::Vector3(1.0f, 1.0f, 1.0f), AZ::Vector3(0.0f, 1.0f, 1.0f)
        };
        const AZStd::vector<AZ::u32> indices = {
            0, 2, 1, 0, 3, 2, // bottom
            4, 5, 6, 4, 6, 7, // top
            0, 1, 5, 0, 5, 4, // front
            2, 3, 7, 2, 7, 6, // back
            1, 2, 6, 1, 6, 5, // right
            3, 0, 4, 3, 4, 7  // left
        };
        const AZStd::vector<AZ::u16> faceMaterials(indices.size() / 3, 0);
        const PhysX::Pipeline::MeshGroup meshGroup; // default export method: triangle mesh

        AZStd::vector<AZ::u8> cooked;
        EXPECT_TRUE(PhysX::Pipeline::CookPhysXMesh(vertices, indices, faceMaterials, &cooked, meshGroup, "pc"));
        EXPECT_FALSE(cooked.empty());
    }
} // namespace PhysXEditorTests

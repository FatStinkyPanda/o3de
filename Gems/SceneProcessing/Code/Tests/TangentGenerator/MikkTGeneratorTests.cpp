/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <gtest/gtest.h>

#include <AzCore/Math/Vector2.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Math/Vector4.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/UnitTest/TestTypes.h>

#include <SceneAPI/SceneData/GraphData/MeshData.h>
#include <SceneAPI/SceneData/GraphData/MeshVertexBitangentData.h>
#include <SceneAPI/SceneData/GraphData/MeshVertexTangentData.h>
#include <SceneAPI/SceneData/GraphData/MeshVertexUVData.h>

#include <Generation/Components/TangentGenerator/TangentGenerators/MikkTGenerator.h>

#include <mikktspace.h>

#include <cstring>

namespace AZ::TangentGeneration::Mesh::MikkT
{
    namespace
    {
        // The MikkT callbacks as they read the mesh for every request, kept here as the reference the generator must
        // match bit for bit: each corner's vertex index asked from the mesh and each normal normalized on every call.
        struct ReferenceData
        {
            const SceneAPI::DataTypes::IMeshData* m_meshData;
            const SceneAPI::DataTypes::IMeshVertexUVData* m_uvData;
            SceneAPI::DataTypes::IMeshVertexTangentData* m_tangentData;
            SceneAPI::DataTypes::IMeshVertexBitangentData* m_bitangentData;
        };

        ReferenceData* Ref(const SMikkTSpaceContext* context)
        {
            return static_cast<ReferenceData*>(context->m_pUserData);
        }

        int RefGetNumFaces(const SMikkTSpaceContext* context)
        {
            return Ref(context)->m_meshData->GetFaceCount();
        }

        int RefGetNumVerticesOfFace(const SMikkTSpaceContext*, const int)
        {
            return 3;
        }

        void RefGetPosition(const SMikkTSpaceContext* context, float posOut[], const int face, const int vert)
        {
            const AZ::Vector3& pos = Ref(context)->m_meshData->GetPosition(Ref(context)->m_meshData->GetVertexIndex(face, vert));
            posOut[0] = pos.GetX();
            posOut[1] = pos.GetY();
            posOut[2] = pos.GetZ();
        }

        void RefGetNormal(const SMikkTSpaceContext* context, float normOut[], const int face, const int vert)
        {
            const AZ::Vector3 normal =
                Ref(context)->m_meshData->GetNormal(Ref(context)->m_meshData->GetVertexIndex(face, vert)).GetNormalizedSafe();
            normOut[0] = normal.GetX();
            normOut[1] = normal.GetY();
            normOut[2] = normal.GetZ();
        }

        void RefGetTexCoord(const SMikkTSpaceContext* context, float texOut[], const int face, const int vert)
        {
            const AZ::Vector2& uv = Ref(context)->m_uvData->GetUV(Ref(context)->m_meshData->GetVertexIndex(face, vert));
            texOut[0] = uv.GetX();
            texOut[1] = uv.GetY();
        }

        void RefSetTSpaceBasic(const SMikkTSpaceContext* context, const float tangent[], const float signValue, const int face, const int vert)
        {
            ReferenceData* data = Ref(context);
            const AZ::u32 vertexIndex = data->m_meshData->GetVertexIndex(face, vert);
            AZ::Vector3 tangentVec3(tangent[0], tangent[1], tangent[2]);
            tangentVec3.NormalizeSafe();
            AZ::Vector3 normal = data->m_meshData->GetNormal(vertexIndex);
            normal.NormalizeSafe();
            const AZ::Vector3 bitangent = normal.Cross(tangentVec3) * signValue;
            data->m_tangentData->SetTangent(vertexIndex, AZ::Vector4(tangentVec3.GetX(), tangentVec3.GetY(), tangentVec3.GetZ(), signValue));
            data->m_bitangentData->SetBitangent(vertexIndex, bitangent);
        }

        void RefSetTSpace(const SMikkTSpaceContext* context, const float tangent[], const float bitangent[], const float magS, const float magT,
            const tbool isOrientationPreserving, const int face, const int vert)
        {
            ReferenceData* data = Ref(context);
            const AZ::u32 vertexIndex = data->m_meshData->GetVertexIndex(face, vert);
            const float flipSign = isOrientationPreserving ? 1.0f : -1.0f;
            data->m_tangentData->SetTangent(vertexIndex, AZ::Vector4(tangent[0] * magS, tangent[1] * magS, tangent[2] * magS, flipSign));
            data->m_bitangentData->SetBitangent(vertexIndex, AZ::Vector3(bitangent[0] * magT, bitangent[1] * magT, bitangent[2] * magT));
        }

        bool ReferenceGenerateTangents(const SceneAPI::DataTypes::IMeshData* meshData, const SceneAPI::DataTypes::IMeshVertexUVData* uvData,
            SceneAPI::DataTypes::IMeshVertexTangentData* tangentData, SceneAPI::DataTypes::IMeshVertexBitangentData* bitangentData,
            SceneAPI::DataTypes::MikkTSpaceMethod method)
        {
            SMikkTSpaceInterface mikkInterface;
            mikkInterface.m_getNumFaces = RefGetNumFaces;
            mikkInterface.m_getNumVerticesOfFace = RefGetNumVerticesOfFace;
            mikkInterface.m_getPosition = RefGetPosition;
            mikkInterface.m_getNormal = RefGetNormal;
            mikkInterface.m_getTexCoord = RefGetTexCoord;
            const bool basic = method == SceneAPI::DataTypes::MikkTSpaceMethod::TSpaceBasic;
            mikkInterface.m_setTSpaceBasic = basic ? RefSetTSpaceBasic : nullptr;
            mikkInterface.m_setTSpace = basic ? nullptr : RefSetTSpace;

            ReferenceData data{ meshData, uvData, tangentData, bitangentData };
            SMikkTSpaceContext context;
            context.m_pInterface = &mikkInterface;
            context.m_pUserData = &data;
            return genTangSpaceDefault(&context) != 0;
        }

        bool SameBits(float a, float b)
        {
            return std::memcmp(&a, &b, sizeof(float)) == 0;
        }
    } // namespace

    class MikkTGeneratorTests : public UnitTest::LeakDetectionFixture
    {
    };

    // A unit quad in the XY plane with U along +X: the tangent points along +X and the orientation is preserved.
    TEST_F(MikkTGeneratorTests, GenerateTangents_PlanarQuad_TangentAlongU)
    {
        SceneData::GraphData::MeshData mesh;
        SceneData::GraphData::MeshVertexUVData uvs;
        const AZ::Vector3 corners[] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 0, 1, 0 } };
        for (const AZ::Vector3& corner : corners)
        {
            mesh.AddPosition(corner);
            mesh.AddNormal(AZ::Vector3(0, 0, 2)); // not unit length: the generator normalizes it
            uvs.AppendUV(AZ::Vector2(corner.GetX(), corner.GetY()));
        }
        mesh.AddFace(0, 1, 2);
        mesh.AddFace(0, 2, 3);

        for (auto method : { SceneAPI::DataTypes::MikkTSpaceMethod::TSpace, SceneAPI::DataTypes::MikkTSpaceMethod::TSpaceBasic })
        {
            SceneData::GraphData::MeshVertexTangentData tangents;
            SceneData::GraphData::MeshVertexBitangentData bitangents;
            tangents.Resize(4);
            bitangents.Resize(4);
            ASSERT_TRUE(GenerateTangents(&mesh, &uvs, &tangents, &bitangents, method));
            for (size_t vertex = 0; vertex < 4; ++vertex)
            {
                const AZ::Vector4& tangent = tangents.GetTangent(vertex);
                EXPECT_NEAR(1.0f, tangent.GetX(), 1e-5f);
                EXPECT_NEAR(0.0f, tangent.GetY(), 1e-5f);
                EXPECT_NEAR(0.0f, tangent.GetZ(), 1e-5f);
                EXPECT_EQ(1.0f, tangent.GetW());
                EXPECT_NEAR(1.0f, bitangents.GetBitangent(vertex).GetY(), 1e-5f);
            }
        }
    }

    // Generated meshes with shared and unshared corners, degenerate faces, zero-length, tiny and long normals and
    // mirrored UVs: the generator's tangents and bitangents must be bit-identical to the reference callbacks' for both
    // MikkT methods.
    TEST_F(MikkTGeneratorTests, GenerateTangents_GeneratedMeshes_BitIdenticalToReferenceCallbacks)
    {
        AZ::u64 state = 0x2545F4914F6CDD1Dull;
        auto next = [&state](AZ::u32 bound)
        {
            state = state * 6364136223846793005ull + 1442695040888963407ull;
            return static_cast<AZ::u32>((state >> 33) % bound);
        };
        auto unit = [&next]()
        {
            return static_cast<float>(next(20001)) / 10000.0f - 1.0f; // [-1, 1] in steps of 1e-4
        };

        size_t comparedVertices = 0;
        for (int meshIndex = 0; meshIndex < 40; ++meshIndex)
        {
            SceneData::GraphData::MeshData mesh;
            SceneData::GraphData::MeshVertexUVData uvs;
            const AZ::u32 vertexCount = 3 + next(60);
            for (AZ::u32 vertex = 0; vertex < vertexCount; ++vertex)
            {
                mesh.AddPosition(AZ::Vector3(unit(), unit(), unit()));
                AZ::Vector3 normal(unit(), unit(), unit());
                switch (next(8))
                {
                case 0:
                    normal = AZ::Vector3::CreateZero();
                    break;
                case 1:
                    normal *= 1e-20f;
                    break;
                case 2:
                    normal *= 1e6f;
                    break;
                default:
                    break;
                }
                mesh.AddNormal(normal);
                uvs.AppendUV(AZ::Vector2(unit() * 4.0f, unit() * 4.0f));
            }
            const AZ::u32 faceCount = 1 + next(80);
            for (AZ::u32 face = 0; face < faceCount; ++face)
            {
                const AZ::u32 a = next(vertexCount);
                const AZ::u32 b = next(8) == 0 ? a : next(vertexCount); // some degenerate faces
                mesh.AddFace(a, b, next(vertexCount));
            }

            for (auto method : { SceneAPI::DataTypes::MikkTSpaceMethod::TSpace, SceneAPI::DataTypes::MikkTSpaceMethod::TSpaceBasic })
            {
                SceneData::GraphData::MeshVertexTangentData tangents, referenceTangents;
                SceneData::GraphData::MeshVertexBitangentData bitangents, referenceBitangents;
                tangents.Resize(vertexCount);
                bitangents.Resize(vertexCount);
                referenceTangents.Resize(vertexCount);
                referenceBitangents.Resize(vertexCount);

                const bool result = GenerateTangents(&mesh, &uvs, &tangents, &bitangents, method);
                const bool referenceResult = ReferenceGenerateTangents(&mesh, &uvs, &referenceTangents, &referenceBitangents, method);
                ASSERT_EQ(referenceResult, result) << "mesh " << meshIndex;

                for (AZ::u32 vertex = 0; vertex < vertexCount; ++vertex)
                {
                    const AZ::Vector4& t = tangents.GetTangent(vertex);
                    const AZ::Vector4& rt = referenceTangents.GetTangent(vertex);
                    const AZ::Vector3& b = bitangents.GetBitangent(vertex);
                    const AZ::Vector3& rb = referenceBitangents.GetBitangent(vertex);
                    const bool same = SameBits(t.GetX(), rt.GetX()) && SameBits(t.GetY(), rt.GetY()) && SameBits(t.GetZ(), rt.GetZ()) &&
                        SameBits(t.GetW(), rt.GetW()) && SameBits(b.GetX(), rb.GetX()) && SameBits(b.GetY(), rb.GetY()) &&
                        SameBits(b.GetZ(), rb.GetZ());
                    ASSERT_TRUE(same) << "mesh " << meshIndex << " vertex " << vertex << " method " << static_cast<int>(method);
                    ++comparedVertices;
                }
            }
        }
        EXPECT_GT(comparedVertices, 1000u);
    }
} // namespace AZ::TangentGeneration::Mesh::MikkT

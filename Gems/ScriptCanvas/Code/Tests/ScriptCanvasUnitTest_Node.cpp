/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Tests/Framework/ScriptCanvasUnitTestFixture.h>
#include <Tests/Mocks/GraphRequestsMock.h>
#include <ScriptCanvas/Core/Node.h>

namespace ScriptCanvasUnitTest
{
    using namespace ScriptCanvas;

    namespace NodeUnitTestStructures
    {
        class TestNode : public Node
        {
        public:
            using Node::AddSlot;

            //! Connects the mock as the graph of this node, which finds it on GraphRequestBus by its ScriptCanvasId.
            void SetupMocks(GraphRequestsMock* graphRequestsMock)
            {
                const ScriptCanvasId scriptCanvasId(AZ::Entity::MakeId());
                graphRequestsMock->BusConnect(scriptCanvasId);
                SetOwningScriptCanvasId(scriptCanvasId);
            }
        };
    };

    class ScriptCanvasNodeUnitTestFixture
        : public ScriptCanvasUnitTestFixture
    {
    protected:
        NodeUnitTestStructures::TestNode* m_testNode;
        ::testing::NiceMock<GraphRequestsMock>* m_graphRequestsMock;

        void SetUp() override
        {
            ScriptCanvasUnitTestFixture::SetUp();

            m_testNode = new NodeUnitTestStructures::TestNode();
            m_graphRequestsMock = new ::testing::NiceMock<GraphRequestsMock>();
            m_testNode->SetupMocks(m_graphRequestsMock);
        };

        void TearDown() override
        {
            delete m_testNode;
            m_graphRequestsMock->BusDisconnect();
            delete m_graphRequestsMock;

            ScriptCanvasUnitTestFixture::TearDown();
        };
    };

    TEST_F(ScriptCanvasNodeUnitTestFixture, GetConnectedNodes_NodeIsEnabled_ReturnExpectedNodeWithSlot)
    {
        using ::testing::_;
        using ::testing::Return;

        // the connected node has the slot the endpoint names
        NodeUnitTestStructures::TestNode expectNode;
        expectNode.SetId(1);
        const SlotId expectSlotId = expectNode.AddSlot(ExecutionSlotConfiguration("In", ConnectionType::Input));
        ASSERT_TRUE(expectSlotId.IsValid());
        AZStd::unordered_multimap<Endpoint, Endpoint> testEndpointMap;
        const Endpoint expectEndpointOut(expectNode.GetEntityId(), expectSlotId);
        testEndpointMap.emplace(Endpoint(), expectEndpointOut);
        ON_CALL(*m_graphRequestsMock, GetConnectedEndpointIterators(_)).WillByDefault(Return(testEndpointMap.equal_range(Endpoint())));
        ON_CALL(*m_graphRequestsMock, FindNode(_)).WillByDefault(Return(&expectNode));
        EndpointsResolved actualNodes = m_testNode->GetConnectedNodes(Slot());
        ASSERT_EQ(1, actualNodes.size());
        EXPECT_TRUE(actualNodes[0].first == &expectNode);
        EXPECT_TRUE(actualNodes[0].second == expectNode.GetSlot(expectSlotId));
        EXPECT_NE(nullptr, actualNodes[0].second);
    }

    TEST_F(ScriptCanvasNodeUnitTestFixture, GetConnectedNodes_EndpointSlotNotOnNode_ReturnEmpty)
    {
        using ::testing::_;
        using ::testing::Return;

        AZStd::unordered_multimap<Endpoint, Endpoint> testEndpointMap;
        testEndpointMap.emplace(Endpoint(), Endpoint());
        ON_CALL(*m_graphRequestsMock, GetConnectedEndpointIterators(_)).WillByDefault(Return(testEndpointMap.equal_range(Endpoint())));
        Node expectNode; // no slot, so not the one the endpoint names
        ON_CALL(*m_graphRequestsMock, FindNode(_)).WillByDefault(Return(&expectNode));
        EndpointsResolved actualNodes = m_testNode->GetConnectedNodes(Slot());
        EXPECT_TRUE(actualNodes.empty());
    }

    TEST_F(ScriptCanvasNodeUnitTestFixture, GetConnectedNodes_NodeIsDisabled_ReturnEmpty)
    {
        using ::testing::_;
        using ::testing::Return;

        // the connected node has the slot the endpoint names, so only its being disabled leaves it out
        NodeUnitTestStructures::TestNode expectNode;
        const SlotId expectSlotId = expectNode.AddSlot(ExecutionSlotConfiguration("In", ConnectionType::Input));
        ASSERT_TRUE(expectSlotId.IsValid());
        AZStd::unordered_multimap<Endpoint, Endpoint> testEndpointMap;
        testEndpointMap.emplace(Endpoint(), Endpoint(expectNode.GetEntityId(), expectSlotId));
        ON_CALL(*m_graphRequestsMock, GetConnectedEndpointIterators(_)).WillByDefault(Return(testEndpointMap.equal_range(Endpoint())));
        expectNode.SetNodeDisabledFlag(NodeDisabledFlag::User);
        ASSERT_FALSE(expectNode.IsNodeEnabled());
        ON_CALL(*m_graphRequestsMock, FindNode(_)).WillByDefault(Return(&expectNode));
        EndpointsResolved actualNodes = m_testNode->GetConnectedNodes(Slot());
        EXPECT_TRUE(actualNodes.size() == 0);
    }
}

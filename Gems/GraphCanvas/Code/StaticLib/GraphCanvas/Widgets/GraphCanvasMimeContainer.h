/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <GraphCanvas/GraphCanvasWidgetsAPI.h>

#include <QString>

#include <AzCore/std/containers/vector.h>
#include <AzCore/Serialization/ObjectStream.h>
#include <AzCore/Serialization/Utils.h>

#include <GraphCanvas/Widgets/GraphCanvasMimeEvent.h>

namespace GraphCanvas
{
    class GraphCanvasMimeContainer
    {
    public:
        AZ_RTTI(GraphCanvasMimeContainer, "{CB8CAB35-B817-4910-AFC2-51881832591E}");
        AZ_CLASS_ALLOCATOR(GraphCanvasMimeContainer, AZ::SystemAllocator);        
        static void Reflect(AZ::ReflectContext* serializeContext);
        
        GraphCanvasMimeContainer() = default;
        GRAPHCANVASWIDGETS_API virtual ~GraphCanvasMimeContainer();
        
        GRAPHCANVASWIDGETS_API bool ToBuffer(AZStd::vector<char>& buffer);        
        GRAPHCANVASWIDGETS_API bool FromBuffer(const char* data, AZStd::size_t size);
        GRAPHCANVASWIDGETS_API bool FromBuffer(const AZStd::vector<char>& buffer);

        AZStd::vector< GraphCanvasMimeEvent* > m_mimeEvents;
    };
}

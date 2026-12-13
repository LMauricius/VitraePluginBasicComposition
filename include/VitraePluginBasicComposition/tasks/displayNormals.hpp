#pragma once

#include "Vitrae/Assets/FrameStore.hpp"
#include "Vitrae/Collections/ComponentRoot.hpp"
#include "Vitrae/Collections/TheoryCollection.hpp"
#include "Vitrae/Workgraph/Compositing/AdaptMethods.hpp"
#include "Vitrae/Workgraph/Shading/Snippet.hpp"

#include "dynasma/standalone.hpp"

namespace VitraePluginBasicComposition
{
    using namespace Vitrae;

    inline void setupDisplayNormals(ComponentRoot &root)
    {
        TheoryCollection &theoryCollection = root.getComponent<TheoryCollection>();

        theoryCollection.registerShaderMethod(
            root.getComponent<ShaderSnippetKeeper>().new_asset({ShaderSnippet::StringParams{
                .inputSpecs =
                    {
                        {"normal_fragment_normalized", TYPE_INFO<glm::vec3>},
                    },
                .outputSpecs =
                    {
                        {"normal_visualized", TYPE_INFO<glm::vec4>},
                    },
                .snippet = R"glsl(
                    normal_visualized = vec4(normal_fragment_normalized * 0.5 + 0.5, 1.0);
                )glsl",
            }}),
            ShaderStageFlag::Fragment | ShaderStageFlag::Compute);

        theoryCollection.registerPropertyOption(StandardParam::fragment_color.name,
                                                "normal_visualized");
    }
}
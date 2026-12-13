#pragma once

#include "Vitrae/Assets/FrameStore.hpp"
#include "Vitrae/Collections/ComponentRoot.hpp"
#include "Vitrae/Collections/TheoryCollection.hpp"
#include "Vitrae/Workgraph/Compositing/ClearRender.hpp"
#include "Vitrae/Workgraph/Compositing/SceneRender.hpp"

#include "dynasma/standalone.hpp"

namespace VitraePluginBasicComposition
{
    using namespace Vitrae;

    inline void setupRenderSilhouette(ComponentRoot &root)
    {
        TheoryCollection &theoryCollection = root.getComponent<TheoryCollection>();

        auto p_clear = root.getComponent<ComposeClearRenderKeeper>().new_asset(
            {ComposeClearRender::SetupParams{.root = root,
                                             .outputTokenNames = {"frame_cleared"}}});
        theoryCollection.registerComposeMethod(p_clear);

        auto p_forwardRender = root.getComponent<ComposeSceneRenderKeeper>().new_asset(
            {ComposeSceneRender::SetupParams{
                .root = root,
                .inputTokenNames = {"frame_cleared"},
                .outputTokenNames = {"scene_silhouette_rendered"},

                .rasterizing =
                    {
                        .vertexPositionOutputPropertyName = "position_view",
                        .modelFormPurpose = Purposes::silhouetting,
                        .cullingMode = CullingMode::Frontface,
                    },
                .ordering =
                    {
                        .generateFilterAndSort = [](const Scene &scene,
                                                    const RenderComposeContext &ctx)
                            -> std::pair<ComposeSceneRender::FilterFunc,
                                         ComposeSceneRender::SortFunc> {
                            return {
                                [](const ModelProp &prop) { return true; },
                                [](const ModelProp &l, const ModelProp &r) { return &l < &r; },
                            };
                        },
                    },
            }});
        theoryCollection.registerComposeMethod(p_forwardRender);

        theoryCollection.registerPropertyOption("scene_rendered", "scene_silhouette_rendered");
    }
}
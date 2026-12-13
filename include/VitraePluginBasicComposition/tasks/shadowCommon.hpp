#pragma once

#include "Vitrae/Assets/FrameStore.hpp"
#include "Vitrae/Collections/ComponentRoot.hpp"
#include "Vitrae/Collections/TheoryCollection.hpp"
#include "Vitrae/Data/PixelTyping.hpp"
#include "Vitrae/Workgraph/Compositing/AdaptMethods.hpp"
#include "Vitrae/Workgraph/Compositing/ClearRender.hpp"
#include "Vitrae/Workgraph/Compositing/FrameToTexture.hpp"
#include "Vitrae/Workgraph/Compositing/SceneRender.hpp"
#include "Vitrae/Workgraph/Shading/Snippet.hpp"

#include "dynasma/standalone.hpp"

namespace VitraePluginBasicComposition
{
using namespace Vitrae;

inline void setupShadowCommon(ComponentRoot &root)
{
    TheoryCollection &theoryCollection = root.getComponent<TheoryCollection>();

    theoryCollection.registerShaderMethod(
        root.getComponent<ShaderSnippetKeeper>().new_asset({ShaderSnippet::StringParams{
            .inputSpecs =
                {
                    {"position_world", TYPE_INFO<glm::vec4>},
                    {"mat_shadow_view", TYPE_INFO<glm::mat4>},
                    {"mat_shadow_proj", TYPE_INFO<glm::mat4>},
                },
            .outputSpecs =
                {
                    {"position_shadow", TYPE_INFO<glm::vec3>},
                    {"position_shadow_view", TYPE_INFO<glm::vec4>},
                },
            .snippet = R"glsl(
                    position_shadow_view = mat_shadow_proj * mat_shadow_view * position_world;
                    position_shadow = position_shadow_view.xyz / position_shadow_view.w * 0.5 + 0.5;
                )glsl",
        }}),
        ShaderStageFlag::Vertex | ShaderStageFlag::Compute);

    theoryCollection.registerComposeMethod(dynasma::makeStandalone<ComposeFrameToTexture>(
        ComposeFrameToTexture::SetupParams<Vitrae::PixelType::DEPTH>{
            .root = root,
            .size{String("ShadowMapSize"), {1024, 1024}},
            .storageFormat = PixelFormat_DEPTH::NORM24,
            .filtering =
                {
                    .horWrap = WrappingType::BORDER_COLOR,
                    .verWrap = WrappingType::BORDER_COLOR,
                    .minFilter = FilterType::NEAREST,
                    .magFilter = FilterType::NEAREST,
                    .useMipMaps = false,
                    .borderColor = glm::vec4{1.0f, 1.0f, 1.0f, 1.0f},
                },
            .textureName = "tex_shadow_adapted",
            .inputTokenNames = {"scene_silhouette_rendered"},
        }));

    theoryCollection.registerComposeMethod(
        dynasma::makeStandalone<ComposeAdaptMethods>(ComposeAdaptMethods::SetupParams{
            .root = root,
            .adaptorAliases =
                {
                    {"fs_target", "fs_shadow"},
                    {"position_view", "position_shadow_view"},
                    {"mat_view", "mat_shadow_view"},
                    {"mat_proj", "mat_shadow_proj"},
                    {"tex_shadow", "tex_shadow_adapted"},
                },
            .desiredOutputs =
                {
                    {
                        "tex_shadow",
                        TYPE_INFO<dynasma::FirmPtr<Texture2D<PixelType::DEPTH>>>,
                    },
                },
            .friendlyName = "Render shadows",
        }));
}
} // namespace VitraePluginBasicComposition
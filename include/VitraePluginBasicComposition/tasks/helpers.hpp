#pragma once

#include "Vitrae/Assets/FrameStore.hpp"
#include "Vitrae/Assets/Material.hpp"
#include "Vitrae/Assets/Texture.hpp"
#include "Vitrae/Collections/ComponentRoot.hpp"
#include "Vitrae/Collections/TheoryCollection.hpp"
#include "Vitrae/Params/Standard.hpp"
#include "Vitrae/Workgraph/Compositing/ClearRender.hpp"
#include "Vitrae/Workgraph/Compositing/SceneRender.hpp"

#include "dynasma/standalone.hpp"

namespace VitraePluginBasicComposition
{
    using namespace Vitrae;

    inline bool isOpaque(const Material &mat)
    {
        auto &matProperties = mat.getProperties();
        if (auto it_tex_diffuse = matProperties.find("tex_diffuse"); it_tex_diffuse != matProperties.end())
        {
            auto p_tex_diffuse =
                (*it_tex_diffuse).second.get<dynasma::FirmPtr<Texture2D<PixelType::REAL_VEC4>>>();

            if (p_tex_diffuse->getProperties()
                    .get(Vitrae::StandardParam::is_transparent.name, false)
                    .get<bool>() == true) {
                return false;
            }
        }
        return true;
    }
}
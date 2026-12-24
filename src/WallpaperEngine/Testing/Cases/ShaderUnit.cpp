#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include "WallpaperEngine/Render/Shaders/ShaderUnit.h"

using namespace WallpaperEngine::Render::Shaders;

TEST_CASE ("A conditional shader include only uses the sampler in its own branch") {
    const int enabled = GENERATE (0, 1);
    CAPTURE (enabled);
    auto files = std::make_unique<WallpaperEngine::FileSystem::Container> ();
    files->getVFS ().add ("shaders/blend.h", "vec4 blend() { return texture(DEPTH_SAMPLER, vec2(0.0)); }");
    const AssetLocator assets (std::move (files));
    const ShaderConstantMap constants;
    const TextureMap textures;
    const ComboMap overrides;
    const std::string source = R"(
#if SOFTBLENDING
#define DEPTH_SAMPLER depthTexture
uniform sampler2D depthTexture;
#include "blend.h"
#endif
uniform vec4 baseColor;
void main() {
#if SOFTBLENDING
    gl_FragColor = blend();
#else
    gl_FragColor = baseColor;
#endif
}
)";

    const ComboMap combos = { { "SOFTBLENDING", enabled } };
    ShaderUnit fragment (
	GLSLContext::UnitType_Fragment, "particle.frag", source, assets, constants, textures, textures, combos,
	overrides
    );
    const auto result
	= GLSLContext::get ().toGlsl ("#version 330\nvoid main() { gl_Position = vec4(0.0); }\n", fragment.compile ());
    CHECK_FALSE (result.second.empty ());
}

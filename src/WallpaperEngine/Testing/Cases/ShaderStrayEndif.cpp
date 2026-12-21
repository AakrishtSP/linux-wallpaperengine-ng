#include <catch2/catch_test_macros.hpp>

#include "WallpaperEngine/Render/Shaders/GLSLContext.h"

using WallpaperEngine::Render::Shaders::GLSLContext;

// The iris shader in the "Hollow Knight Oled Monitor" workshop scene closes one #if twice;
// Wallpaper Engine ignores the extra #endif, so it has to compile here too.
TEST_CASE ("A stray #endif in a workshop shader is dropped", "[shaders]") {
    const std::string vertex = "#version 330\r\n"
			       "in vec3 a_Position;\r\n"
			       "void main () {\r\n"
			       "#if 1\r\n"
			       "    gl_Position = vec4 (a_Position, 1.0);\r\n"
			       "#endif\r\n"
			       "#endif\r\n"
			       "}\r\n";
    const std::string fragment = "#version 330\nout vec4 color;\nvoid main () { color = vec4 (1.0); }\n";

    const auto [glslVertex, glslFragment] = GLSLContext::get ().toGlsl (vertex, fragment);

    REQUIRE_FALSE (glslVertex.empty ());
    REQUIRE_FALSE (glslFragment.empty ());
    // the original source is kept only as comments, so the driver never sees the extra #endif
    const auto original = glslVertex.find ("// #version 330");
    REQUIRE (original != std::string::npos);
    CHECK (glslVertex.find ("\n#endif", original) == std::string::npos);
}

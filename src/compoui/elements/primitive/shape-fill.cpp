#include "shape-fill.hpp"
#include "../../glad/glad.h"
#include <memory>

const char* CUI::Primitive::ShapeFill::fragmentSource = R"(
    #version 460 core

    layout(location = 2) uniform vec4 uColor;

    in vec2 vLocalUV;
    in vec2 vLocalPixel;

    out vec4 outColor;

    float sdf();

    void main() {
        float d = sdf();
        float t = clamp(0.5 - d, 0.0, 1.0);

        outColor = uColor * t;
        outColor.rgb /= outColor.a;
    }
)";

CUI::Primitive::ShapeFill::ShapeFill(
    Val<Color> color,
    std::shared_ptr<Shape::Shape> shape,
    Val<Vec2> size
)
    : ShapePrimitive(shape, fragmentSource), color(color), size(size) { }

void CUI::Primitive::ShapeFill::setDerivedUniforms(CUI::Rect rect) {
    Color col = color.get().premultiply();
    glUniform4fv(2, 1, &col.r);

    ShapePrimitive::setDerivedUniforms(rect);
}
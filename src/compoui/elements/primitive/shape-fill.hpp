#pragma once

#include "../../cui.hpp"
#include "../../color.hpp"
#include "shape.hpp"
#include "../../value/value.hpp"
#include <memory>

namespace CUI::Primitive {
    // Fills the shape with a solid color.
    // Natural size is zero (can be overridden)
    class ShapeFill : public ShapePrimitive {
        static const char* fragmentSource;

    public:
        ShapeFill(
            Val<Color> color,
            std::shared_ptr<Shape::Shape> shape,
            Val<Vec2> size
        );

        Vec2 naturalSize(Vec2 availableSpace) override {
            return size.get();
        }

        void setDerivedUniforms(CUI::Rect) override;

        // Fill color
        Val<Color> color;

        // Natural size, defaults to 0
        Val<Vec2> size;
    };
}

namespace CUI::Factories {
    // Fills the shape with a solid color.
    // Natural size is zero (can be overridden)
    inline std::shared_ptr<CUI::Primitive::ShapeFill> ShapeFill(
        std::shared_ptr<Shape::Shape> shape,
        Val<Color> color,
        Val<Vec2> size = Vec2{0,0}
    ) {
        return std::make_shared<CUI::Primitive::ShapeFill>(color, shape, size);
    }
}
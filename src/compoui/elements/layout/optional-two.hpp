#pragma once

#include "../../cui.hpp"
#include "../../value/value.hpp"
#include <memory>

namespace CUI::Layout {
    // Conditionally renders its child.
    // Natural size is that of its child, even when not visible .
    class OptionalTwo : public Element {
    public:
        // The element to possibly render
        ElementPtr child, elseChild;

        Val<bool> visible;

        OptionalTwo(ElementPtr child, ElementPtr elseChild, Val<bool> visible)
            : child(child), elseChild(elseChild), visible(visible) {}

        void draw(CUI::Rect rect) override {
            Element::draw(rect);

            if (visible.get()) {
                if(child) child->draw(rect);
            } else {
                if(elseChild) elseChild->draw(rect);
            }
        }

        // Report natural size of the child
        Vec2 naturalSize(Vec2 availableSpace) override {
            if (visible.get()) {
                if(child) return child->naturalSize(availableSpace);
            } else {
                if(elseChild) return elseChild->naturalSize(availableSpace);
            }
            return {0,0};
        }
    };
}

namespace CUI::Factories {
    // Conditionally renders one of two children.
    // Either child can be nullptr.
    // Natural size is that of the active child, or 0 if nullptr
    inline std::shared_ptr<Layout::OptionalTwo> OptionalTwo(Val<bool> condition, ElementPtr trueChild, ElementPtr falseChild) {
        return std::make_shared<Layout::OptionalTwo>(trueChild, falseChild, condition);
    }
}
#pragma once
#include "../../cui.hpp"
#include "../../util/size-fallback.hpp"
#include "../../rect.hpp"
#include "../../value/value.hpp"
#include <vector>

namespace CUI::Layout {
    // Positions elements anywhere you want relative to itself.
    // Does not have natural size.
    class Freeform : public Element {
      public:
        struct Child {
            // Location and size of the child, relative to the parent
            Val<Rect> rect;
            ElementPtr element;
        };

        Freeform(std::vector<Child> children) : children(children) {}
        
        std::vector<Child> children;

        void draw(Rect rect) override {
            Element::draw(rect);

            for (Child &child : children) {
                Vec2 naturalSize = child.element->naturalSize({0,0});
                Rect childRect = sizeFallback(child.rect.get(), naturalSize);
                if(childRect.size.x == 0 || childRect.size.y == 0) continue;

                if(childRect.pos.x < 0)
                    childRect.pos.x += rect.size.x - childRect.size.x + 1;
                if(childRect.pos.y < 0)
                    childRect.pos.y += rect.size.y - childRect.size.y + 1;

                childRect.pos += rect.pos;

                child.element->draw(childRect);
                // if(isDebugTarget())
                //     ctx->drawRect(childRect, DebugColors::rect);
            }
        }
    };
}

namespace CUI::Factories {
    // Positions elements anywhere you want relative to itself.
    // Does not have natural size.
    inline std::shared_ptr<CUI::Layout::Freeform> Freeform(std::vector<CUI::Layout::Freeform::Child> children) {
        return std::make_shared<CUI::Layout::Freeform>(children);
    }
}
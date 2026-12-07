#pragma once

#include "../../cui.hpp"
#include "../../value/value.hpp"
#include <cmath>
#include <memory>
#include <vector>

namespace CUI::Layout {
    // Positions elements in a straight vertical/horizontal line
    class List : public Element {
      public:
        std::vector<ElementPtr> children;
        Val<float> gap;
        Orientation orientation;
        bool expand;

        List(std::vector<ElementPtr> children, Val<float> gap = 0, Orientation orientation = vertical, bool expand = false) 
            : children(children), gap(gap), orientation(orientation), expand(expand) {}

        Vec2 naturalSize(Vec2 availableSpace) override {
            float gap = this->gap.get();

            if(orientation == vertical) { 
                float h = 0, w = 0;
                for (auto &child : children) {
                    Vec2 size = child->naturalSize({availableSpace.x, INFINITY});
                    h += size.y + gap;
                    w = std::max(w, size.x);
                }
                return {w, h - gap}; // because there's n-1 gaps
            } else {
                float h = 0, w = 0;
                for (auto &child : children) {
                    Vec2 size = child->naturalSize({INFINITY, availableSpace.y});
                    w += size.x + gap;
                    h = std::max(h, size.y);
                }
                return {w - gap, h}; // n-1 gaps
            }
        }

        void draw(Rect rect) override {
            Element::draw(rect);
            float gap = this->gap.get();

            if(orientation == vertical) {
                float y = 0;
                float childHeight = expand ? (rect.size.y + gap) / children.size() - gap : 0;

                for (auto &child : children) {
                    float height = expand ? childHeight : child->naturalSize({INFINITY, rect.size.x}).y;
                    Rect childRect{
                        Vec2{0, y} + rect.pos, 
                        {rect.size.x, height}
                    };
                    child->draw(childRect);
                    y += height + gap;
                }
            } 
            else {
                float x = 0;
                float childWidth = expand ? (rect.size.x + gap) / children.size() - gap : NAN;

                for (auto &child : children) {
                    float width = expand ? childWidth : child->naturalSize({rect.size.y, INFINITY}).x;
                    Rect childRect{
                        Vec2{ x, 0 } + rect.pos,
                        {width, rect.size.y}
                    };
                    child->draw(childRect);
                    x += width + gap;
                }
            }
        }
    };
}

namespace CUI::Factories {
    /// Places children in a straight line, with a gap between them.
    /// @param gap The spacing between two adjacent children
    /// @param orientation The axis to place children
    /// @param expand Whether children should equally fill available space in the list axis, instead of taking their natural size.
    inline std::shared_ptr<Layout::List> List(Val<float> gap, Orientation orientation, bool expand, std::vector<ElementPtr> children) {
        return std::make_shared<Layout::List>(children, gap, orientation, expand);
    }

    /// Places children in a straight line, with a gap between them.
    /// @param gap The spacing between two adjacent children
    /// @param orientation The axis to place children
    inline std::shared_ptr<Layout::List> List(Val<float> gap, Orientation orientation, std::vector<ElementPtr> children) {
        return std::make_shared<Layout::List>(children, gap, orientation);
    }

    /// Places children in a straight line.
    /// @param orientation The axis to place children
    inline std::shared_ptr<Layout::List> List(Orientation orientation, std::vector<ElementPtr> children) {
        return std::make_shared<Layout::List>(children, 0, orientation);
    }

    /// Places children in a straight vertical line, with a gap between them.
    /// @param gap The spacing between two adjacent children
    inline std::shared_ptr<Layout::List> List(Val<float> gap, std::vector<ElementPtr> children) {
        return std::make_shared<Layout::List>(children, gap);
    }

    /// Places children in a straight vertical line.
    inline std::shared_ptr<Layout::List> List(std::vector<ElementPtr> children) {
        return std::make_shared<Layout::List>(children, 0);
    }
}
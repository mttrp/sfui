//
// Created by metatropeas on 11/7/26.
//

#include "VContainerElement.hpp"

namespace sfui {
void VContainerElement::fit_impl() {
    float w = 0.0f;
    float h = margin;
    for (int i = 0; i < elements.size(); i++) {
        auto* e = elements[i];
        if (e->bounds.width > w) {
            w = e->bounds.width;
        }

        h += e->bounds.height;
        if (i != elements.size() - 1)
            h += spacing;
    }
    h += margin;

    w += margin * 2.0f;

    bounds.width = w;
    bounds.height = h;

    back.setSize({w, h});
}

void VContainerElement::layout_impl() {
    float x = margin + back.getPosition().x;
    float y = margin + back.getPosition().y;
    for (auto* e : elements) {
        e->setPosition({x, y});

        y += e->bounds.height;
        y += spacing;
    }
}
} // sfui
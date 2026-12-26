//
// Created by metatropeas on 11/7/26.
//

#include "HContainerElement.hpp"

namespace sfui {

void HContainerElement::fit_impl() {
    float w = margin;
    float h = 0.0f;
    for (int i = 0; i < elements.size(); i++) {
        auto* e = elements[i];
        if (e->bounds.height > h) {
            h = e->bounds.height;
        }

        w += e->bounds.width;
        if (i != elements.size() - 1)
            w += spacing;
    }

    w += margin;

    h += margin * 2.0f;

    bounds.width = w;
    bounds.height = h;

    back.setSize({w, h});
}

void HContainerElement::layout_impl() {
    float x = margin + back.getPosition().x;
    float y = margin + back.getPosition().y;
    for (auto* e : elements) {
        e->setPosition({x, y});

        x += e->bounds.width;
        x += spacing;
    }
}
}

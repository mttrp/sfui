//
// Created by metatropeas on 11/6/26.
//

#include "ButtonInterface.hpp"

#include <utility>

#include "sfui-io.hpp"

namespace sfui {
ButtonInterface::ButtonInterface(Type type)
    : Element(type) {
    mask.setFillColor(sf::Color::Transparent);
}

void ButtonInterface::setCallback(button_callback cb) {
    callback = std::move(cb);
}

void ButtonInterface::setPosition(const sf::Vector2f &pos) {
    mask.setPosition(pos);
    mask.setSize(bounds.getSize());
    bounds.left = pos.x;
    bounds.top = pos.y;
}

void ButtonInterface::update() {
    if (invisible)
        return;

    if (locked) {
        pressed = hovered = false;
        return;
    }

    if (bounds.contains(io_mouse_get_local_pos())) {
        hovered = true;

        if (io_mouse_button_pressed(sf::Mouse::Left)) {
            if (pressed) {
                if (!holdable)
                    return;
            }

            pressed = true;
            if (callback)
                callback(this);
            return;
        }
        pressed = false;
        goto end;
    }

    hovered = false;
    pressed = false;

    end:

    update_impl();
}

void ButtonInterface::draw() {
    if (invisible)
        return;

    draw_impl();

    if (pressed || locked) {
        mask.setFillColor(sf::Color(0, 0, 0, 128));
        io_draw_callback(mask);
    }
    else if (hovered) {
        mask.setFillColor(sf::Color(255, 255, 255, 128));
        io_draw_callback(mask);
    }
}
} // app
//
// Created by metatropeas on 11/6/26.
//

#pragma once
#include <functional>
#include <SFML/Graphics/RectangleShape.hpp>

#include "Element.hpp"

namespace sfui {

class ButtonInterface;

using button_callback = std::function<void(ButtonInterface*)>;
const button_callback void_cb = [](auto){};

class ButtonInterface : public Element {
protected:
    sf::RectangleShape mask;
    button_callback callback;

    bool hovered = false;
    bool pressed = false;

    virtual void update_impl() = 0;
    virtual void draw_impl() = 0;
public:
    bool holdable = false;

    explicit ButtonInterface(Type type);

    void setCallback(button_callback cb);

    void setPosition(const sf::Vector2f& pos) override;

    void update() final;
    void draw() final;
};

} // app

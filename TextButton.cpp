//
// Created by metatropeas on 11/9/26.
//

#include "TextButton.hpp"

#include "sfui-io.hpp"

namespace sfui {
TextButton::TextButton(const std::string &string, float margin)
    : ButtonInterface(Type::TextButton), margin(margin) {
    inner = new LabelElement(string);

    bounds.width = inner->bounds.width + margin * 2.0f;
    bounds.height = inner->bounds.height + margin * 2.0f;

    back.setOutlineThickness(margin / 2.0f);
    back.setFillColor(sf::Color(32, 32, 32));
    back.setOutlineColor(sf::Color(192, 192, 192));
    back.setSize(bounds.getSize());
}

void TextButton::setPosition(const sf::Vector2f &pos) {
    ButtonInterface::setPosition(pos);

    back.setPosition(pos);
    inner->setPosition(pos + sf::Vector2f{margin, margin});
    bounds.left = pos.x;
    bounds.top = pos.y;
}

void TextButton::update_impl() {
    inner->update();
}

void TextButton::draw_impl() {
    io_draw_callback(back);
    inner->draw();
}
}

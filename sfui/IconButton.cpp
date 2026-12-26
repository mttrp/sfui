//
// Created by metatropeas on 11/9/26.
//

#include "IconButton.hpp"

#include <SFML/Graphics/Texture.hpp>

#include "sfui-io.hpp"

namespace sfui {
IconButton::IconButton(const std::string &txrName)
    : ButtonInterface(Type::IconButton) {
    auto& txr = io_get_texture("hud/" + txrName);

    sprite.setTexture(txr);
    sprite.setScale(2, 2);

    bounds.width = txr.getSize().x * 2;
    bounds.height = txr.getSize().y * 2;
}

void IconButton::setPosition(const sf::Vector2f &pos) {
    ButtonInterface::setPosition(pos);

    sprite.setPosition(pos);

    bounds.left = pos.x;
    bounds.top = pos.y;
}

void IconButton::update_impl() {

}

void IconButton::draw_impl() {
    io_draw_callback(sprite);
}
}

//
// Created by metatropeas on 11/9/26.
//

#pragma once
#include <SFML/Graphics/Sprite.hpp>

#include "ButtonInterface.hpp"

namespace sfui {

class IconButton : public ButtonInterface {
    sf::Sprite sprite;
public:
    explicit IconButton(const std::string& txrName);

    void setPosition(const sf::Vector2f &pos) override;

    void update_impl() override;
    void draw_impl() override;
};

}

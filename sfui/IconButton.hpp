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

    void setColor(const sf::Color& color);
    void setTexture(const sf::Texture& newTexture);

    const sf::Color& getColor() const { return sprite.getColor(); }
                                            // iconbutton is supposed to never have a 'null' texture
    const sf::Texture& getTexture() const { return *sprite.getTexture(); }

    void setPosition(const sf::Vector2f &pos) override;

    void update_impl() override;
    void draw_impl() override;
};

}

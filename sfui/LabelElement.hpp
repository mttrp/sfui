//
// Created by metatropeas on 11/8/26.
//

#pragma once
#include <string>
#include <SFML/Graphics/Text.hpp>

#include "Element.hpp"

namespace sfui {

class LabelElement : public Element {
    sf::Text text;
public:
    explicit LabelElement(const std::string& string);

    void setString(const std::string& string);
    void setFillColor(const sf::Color& color);

    void setPosition(const sf::Vector2f &pos) override;

    void update() override;
    void draw() override;
};

}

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

    void fit();
public:
    explicit LabelElement(const sf::String& string);

    void setString(const sf::String& string);
    void setFillColor(const sf::Color& color);
    void setCharacterSize(unsigned int size);

    const sf::String& getString() const { return text.getString(); }
    const sf::Color& getFillColor() const { return text.getFillColor(); }
    unsigned int getCharacterSize() const { return text.getCharacterSize(); }

    void setPosition(const sf::Vector2f &pos) override;

    void update() override;
    void draw() override;
};

}

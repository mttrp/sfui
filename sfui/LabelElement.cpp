//
// Created by metatropeas on 11/8/26.
//

#include "LabelElement.hpp"

#include "ContainerInterface.hpp"
#include "sfui-io.hpp"

namespace sfui {
void LabelElement::fit() {
    float xs = text.getCharacterSize() / 2.0f;
    float ys = text.getCharacterSize();

    float w = 0.0f;
    float h = 0.0f;

    float x = 0.0f;
    float y = ys;

    const auto str = text.getString();

    for (int i = 0; i < str.getSize(); i++) {
        if (str[i] == '\n') {
            if (x > w) {
                w = x;
            }
            x = 0.0f;
            y += ys;
            continue;
        }
        x += xs;
    }

    if (x > w)
        w = x;
    h = y;

    bounds.width = w;
    bounds.height = h;

    if (parent)
        parent->rebuild();
}

LabelElement::LabelElement(const sf::String &string)
    : Element(Type::Label) {
    text.setFont(io_get_default_font());
    text.setCharacterSize(24);

    setString(string);
}

void LabelElement::setString(const sf::String &string) {
    text.setString(string);
    fit();
}

void LabelElement::setFillColor(const sf::Color &color) {
    text.setFillColor(color);
}

void LabelElement::setCharacterSize(unsigned int size) {
    text.setCharacterSize(size);
    fit();
}

void LabelElement::setPosition(const sf::Vector2f &pos) {
    text.setPosition(pos);
    bounds.left = pos.x;
    bounds.top = pos.y;
}

void LabelElement::update() {
    if (invisible)
        return;
}

void LabelElement::draw() {
    if (invisible)
        return;
    io_draw_callback(text);
}
} // gui
// app
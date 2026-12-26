//
// Created by metatropeas on 11/9/26.
//

#include "ScrollBarElement.hpp"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTexture.hpp>
#include <utility>

#include "sfui-io.hpp"

namespace sfui {

void ScrollBarElement::grab() {
    // TODO: piece of shit
    float y = io_mouse_get_local_pos().y;

    y -= getPosition().y;
    y = 100.0f * ((length - y) / length);
    y += scrollerCircle.getRadius();

    setValue(y);
}

ScrollBarElement::ScrollBarElement(float length, bool showPercentage)
    : Element(Type::ScrollBar), showPercentage(showPercentage), length(length) {
    scrollerCircle.setRadius(8.0f);
    scrollerCircle.setOrigin(scrollerCircle.getRadius(), scrollerCircle.getRadius());

    barRect.setSize({scrollerCircle.getRadius() / 2.0f, length});
    barRect.setOrigin(-scrollerCircle.getRadius() / 2.0 - barRect.getSize().x / 2.0f, 0.0f);

    text.setFont(io_get_default_font());
    text.setFillColor(sf::Color::White);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(1.8f);
    text.setCharacterSize(24);

    margin = scrollerCircle.getRadius() * 2.0f;

    float w = scrollerCircle.getRadius() * 2.0f;
    float h = barRect.getSize().y + w;
    h += margin * 2.0f;

    bounds.width = w;
    bounds.height = h;

    text.setOrigin(scrollerCircle.getRadius(), text.getCharacterSize() / 2.0f + 6);

    setValue(0.0f);
}

void ScrollBarElement::setPosition(const sf::Vector2f &pos) {
    barRect.setPosition(pos);
    barRect.move(0, margin);

    bounds.left = pos.x;
    bounds.top = pos.y;

    setValue(val);
}

void ScrollBarElement::setValue(float val) {
    val = std::clamp(val, 0.0f, 100.0f);
    if (this->val != val) {
        this->val = val;
        interactionClock.restart();
        if (callback)
            callback(this);
    }

    float perc = val / 100.0f;

    float x = bounds.left + bounds.width / 2.0f;
    float y = bounds.top + length - length * perc;

    scrollerCircle.setPosition(x, y + margin);
}

void ScrollBarElement::setCallback(scroll_callback cb) {
    callback = std::move(cb);
    callback(this);
}

void ScrollBarElement::onLocked() {
    barRect.setFillColor(sf::Color(128, 128, 128, 255));
    scrollerCircle.setFillColor(sf::Color(128, 128, 128, 255));
}

void ScrollBarElement::onUnlocked() {
    barRect.setFillColor(sf::Color::White);
    scrollerCircle.setFillColor(sf::Color::White);
}

void ScrollBarElement::update() {
    if (invisible || locked)
        return;

    if (grabbed) {
        grab();

        if (!sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            io_set_cursor_visible(true);

            grabbed = false;
        }
        return;
    }

    auto mousePos = io_mouse_get_local_pos();

    auto frameScroll = io_mouse_get_frame_scroll();
    if (bounds.contains(mousePos) && frameScroll != 0.0f) {
        setValue(getValue() + frameScroll * 2.0f);
        return;
    }

    auto scrollBounds = scrollerCircle.getGlobalBounds();

    if (scrollBounds.contains(mousePos)) {
        io_set_cursor(sf::Cursor::Hand);

        if (io_mouse_button_pressed(sf::Mouse::Left)) {
            io_set_cursor_visible(false);

            grabbed = true;
        }
        else {
            hovered = true;
        }

        return;
    }
    hovered = false;
    io_set_cursor(sf::Cursor::Arrow);

}

void ScrollBarElement::draw() {
    if (invisible)
        return;

    io_draw_callback(barRect);
    io_draw_callback(scrollerCircle);

    if (showPercentage &&
        interactionClock.getElapsedTime() < interactionDelay) {
        text.setPosition(scrollerCircle.getPosition());
        std::string str = std::to_string(int(val)) + '%';
        text.setString(str);
        io_draw_callback(text);
    }
}
}

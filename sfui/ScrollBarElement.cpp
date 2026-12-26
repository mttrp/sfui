//
// Created by metatropeas on 11/9/26.
//

#include "ScrollBarElement.hpp"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTexture.hpp>

#include "sfui-io.hpp"

namespace sfui {
void ScrollBarElement::prerender(float length) {
    // constexpr int DIVISIONS_NUM = 20;
    constexpr float WIDTH = 16.0f;
    constexpr float THICKNESS = WIDTH / 8.0f;
    constexpr float OUTLINE = 1.0f;

    // float divStep = (length) / DIVISIONS_NUM;

    sf::RenderTexture canvas;
    canvas.create(WIDTH, length);
    canvas.clear(sf::Color::Transparent);

    sf::RectangleShape rect;
    rect.setFillColor(sf::Color(255, 255, 255));
    rect.setOutlineThickness(OUTLINE);
    rect.setOutlineColor(sf::Color::Black);
    rect.setSize(sf::Vector2f(THICKNESS, length - OUTLINE * 2.0f));
    rect.setPosition(WIDTH / 2.0f - THICKNESS / 2.0f - OUTLINE, OUTLINE);

    canvas.draw(rect);

    // rect.setSize(sf::Vector2f(WIDTH - OUTLINE * 2.0f, THICKNESS));
    // rect.setPosition(OUTLINE, OUTLINE);
    // for (int i = 0; i < DIVISIONS_NUM; i++) {
    //     canvas.draw(rect);
    //     rect.move(0, divStep);
    // }

    barTexture = canvas.getTexture();
    barSprite.setTexture(barTexture);
    barSprite.setScale(2, 2);
}

void ScrollBarElement::grab() {
    auto delta = -io_mouse_get_frame_scroll() / 1.5f;

    setValue(getValue() + delta);
}

ScrollBarElement::ScrollBarElement(float length, bool showPercentage)
    : Element(Type::ScrollBar), showPercentage(showPercentage) {
    auto& txr = io_get_texture("hud/scroller.png");
    scrollerSprite.setTexture(txr);
    scrollerSprite.setScale(2, 2);
    scrollerSprite.setOrigin((sf::Vector2f)txr.getSize() / 2.0f);

    text.setFont(io_get_default_font());
    text.setFillColor(sf::Color::White);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(1.0f);
    text.setCharacterSize(24);

    prerender(length);

    margin = txr.getSize().y;

    float w = barTexture.getSize().x * 2.0f;
    float h = barTexture.getSize().y * 2.0f;
    if (txr.getSize().x * 2.0f > w) {
        w = txr.getSize().x * 2.0f;
        float off = w - barTexture.getSize().x * 2.0f;
        off /= 4.0f;
        barSprite.setOrigin(-off, 0);
    }
    h += margin * 2.0f;

    bounds.width = w;
    bounds.height = h;

    text.setOrigin(txr.getSize().x, text.getCharacterSize() / 2.0f + 6);

    setValue(0.0f);
}

void ScrollBarElement::setPosition(const sf::Vector2f &pos) {
    barSprite.setPosition(pos);
    barSprite.move(0, margin);

    bounds.left = pos.x;
    bounds.top = pos.y;

    setValue(val);
}

void ScrollBarElement::setValue(float val) {
    val = std::clamp(val, 0.0f, 100.0f);
    this->val = val;

    float perc = val / 100.0f;

    float h = barTexture.getSize().y * 2.0f;

    float x = bounds.left + bounds.width / 2.0f;
    float y = bounds.top + h - h * perc;

    scrollerSprite.setPosition(x, y + margin);
}

void ScrollBarElement::onLocked() {
    barSprite.setColor(sf::Color(128, 128, 128, 255));
    scrollerSprite.setColor(sf::Color(128, 128, 128, 255));
}

void ScrollBarElement::onUnlocked() {
    barSprite.setColor(sf::Color::White);
    scrollerSprite.setColor(sf::Color::White);
}

void ScrollBarElement::update() {
    if (hidden || locked)
        return;

    if (grabbed) {
        grab();

        if (!sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            io_set_cursor_visible(true);
            //io::evproc::keep_mouse_centered = false;

            auto pos = (sf::Vector2i)scrollerSprite.getPosition();
            pos += (sf::Vector2i)scrollerSprite.getTexture()->getSize() / 2;
            io_mouse_set_pos(pos);

            grabbed = false;
        }
        return;
    }

    auto scrollBounds = scrollerSprite.getGlobalBounds();

    if (scrollBounds.contains(io_mouse_get_local_pos())) {
        io_set_cursor(sf::Cursor::Hand);

        if (io_mouse_button_pressed(sf::Mouse::Left)) {
            grabbed = true;
            io_set_cursor_visible(false);
            //io::evproc::keep_mouse_centered = true;
        }
        else {
            hovered = true;
        }
    }
    else {
        hovered = false;
        io_set_cursor(sf::Cursor::Arrow);
    }
}

void ScrollBarElement::draw() {
    if (hidden)
        return;

    io_draw_callback(barSprite);
    io_draw_callback(scrollerSprite);

    if (showPercentage && (hovered || grabbed)) {
        text.setPosition(scrollerSprite.getPosition());
        std::string str = std::to_string(int(val)) + '%';
        text.setString(str);
        io_draw_callback(text);
    }
}
}

//
// Created by metatropeas on 12/25/26.
//
#pragma once
#include <iostream>
#include <map>
#include <optional>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Cursor.hpp>

#include "main.hpp"

namespace {

std::map<std::string, sf::Texture> txrs;
std::optional<sf::Font> font;
sf::Cursor cursor;
sf::Cursor::Type cursorType;

}

namespace sfui {

void io_draw_callback(const sf::Drawable& drawable) {
    window.draw(drawable);
}

const sf::Texture& io_get_texture(const std::string& path) {
    std::string totalPath = "data/" + path;

    auto it = txrs.find(totalPath);
    if (it == txrs.end()) {
        auto& txr = txrs[totalPath];
        if (!txr.loadFromFile(totalPath)) {
            std::cout << "Skill issue by " << totalPath << std::endl;
            std::abort();
        }
        return txr;
    }
    return it->second;
}
const sf::Font& io_get_default_font() {
    if (!font) {
        font = {};
        font->loadFromFile("data/PxPlus_IBM_EGA_8x14.ttf");
    }
    return *font;
}

sf::Vector2f io_mouse_get_local_pos() {
    return (sf::Vector2f)sf::Mouse::getPosition(window);
}
sf::Vector2f io_mouse_get_global_pos() {
    return window.mapPixelToCoords(sf::Mouse::getPosition(window));
}
float io_mouse_get_frame_scroll() {
    return frame_scroll;
}
void io_mouse_set_pos(const sf::Vector2i& pos) {
    sf::Mouse::setPosition(pos);
}

void io_set_cursor_visible(bool visible) {
    window.setMouseCursorVisible(visible);
}
void io_set_cursor(sf::Cursor::Type type) {
    if (cursorType == type)
        return;
    cursor.loadFromSystem(type);
    cursorType = type;
    window.setMouseCursor(cursor);
}

bool io_mouse_button_pressed(sf::Mouse::Button button) {
    return sf::Mouse::isButtonPressed(button);
}

}

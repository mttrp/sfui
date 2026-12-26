#pragma once
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Cursor.hpp>

namespace sf {
class Font;
}

namespace sfui {

// These are the functions you have to implement yourself in your program.

void io_draw_callback(const sf::Drawable& drawable);

const sf::Texture& io_get_texture(const std::string& path);
const sf::Font& io_get_default_font();

sf::Vector2f io_mouse_get_local_pos();
sf::Vector2f io_mouse_get_global_pos();
float io_mouse_get_frame_scroll(); // TODO: whaet the fuck is this name
void io_mouse_set_pos(const sf::Vector2i& pos);

void io_set_cursor_visible(bool visible);
void io_set_cursor(sf::Cursor::Type type);

bool io_mouse_button_pressed(sf::Mouse::Button button);

}

//
// Created by metatropeas on 11/9/26.
//

#pragma once
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>

#include "Element.hpp"

namespace sfui {

class ScrollBarElement : public Element {
    sf::Texture barTexture;
    sf::Sprite scrollerSprite;
    sf::Sprite barSprite;
    sf::Text text;

    float val = 0.0f;

    float margin = 0.0f;
    bool grabbed = false;
    bool hovered = false;

    void prerender(float length);

    void grab();
public:
    ScrollBarElement(float length, bool showPercentage);

    bool showPercentage = false;

    void setPosition(const sf::Vector2f &pos) override;

    // 0.0f - 100.0f
    void setValue(float val);
    float getValue() const {
        return val;
    }

    void onLocked() override;
    void onUnlocked() override;

    void update() override;
    void draw() override;
};

}

//
// Created by metatropeas on 11/9/26.
//

#pragma once
#include <functional>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Clock.hpp>

#include "Element.hpp"

namespace sfui {

class ScrollBarElement;

using scroll_callback = std::function<void(ScrollBarElement*)>;

class ScrollBarElement : public Element {
    sf::Text text;
    sf::RectangleShape barRect;
    sf::CircleShape scrollerCircle;

    float val = 0.0f;

    float length = 0.0f;
    float margin = 0.0f;

    bool grabbed = false;
    bool hovered = false;
    sf::Clock interactionClock;

    bool showPercentage = false;

    void grab();
protected:
    scroll_callback callback;

    // seconds to temporarily display percentage after any kind of interaction
    sf::Time interactionDelay = sf::seconds(0.5f);
public:
    ScrollBarElement(float length, bool showPercentage);

    void setPosition(const sf::Vector2f &pos) override;

    // 0.0f - 100.0f
    void setValue(float val);
    void setCallback(scroll_callback cb);

    float getValue() const {
        return val;
    }

    void onLocked() override;
    void onUnlocked() override;

    void update() override;
    void draw() override;
};

}

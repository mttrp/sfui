//
// Created by metatropeas on 11/9/26.
//

#pragma once
#include "ButtonInterface.hpp"
#include "LabelElement.hpp"

namespace sfui {

class TextButton : public ButtonInterface {
    sf::RectangleShape back;
    LabelElement* inner = nullptr;

    float margin = 0.0f;
public:

    TextButton(const sf::String& string, float margin);

    // this one feels really wrong to me but at the same time it is a flexible approach so why not
    LabelElement* getLabel() { return inner; }

    void setPosition(const sf::Vector2f &pos) override;

    void update_impl() override;
    void draw_impl() override;
};

}

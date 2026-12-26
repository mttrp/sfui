//
// Created by metatropeas on 11/7/26.
//

#pragma once
#include <vector>
#include <SFML/Graphics/RectangleShape.hpp>

#include "Element.hpp"

namespace sfui {

class ContainerInterface : public Element {
protected:
    sf::RectangleShape back;
    float margin = 0.0f;
    float spacing = 0.0f;

    // Layout inner elements
    virtual void layout() = 0;
    // Resize outer body
    virtual void fit() = 0;
public:
    ContainerInterface(Type type, float margin, float spacing);
    ~ContainerInterface() override;

    std::vector<Element*> elements;

    std::vector<Element*> querySelector(const std::string& attr);
    std::vector<Element*> recursiveSelector() const;

    // layout() + fit()
    void rebuild();

    void push(Element* el);
    void pop(Element* el);

    void makeTransparent();

    float getMargin() const { return margin; }
    float getSpacing() const { return spacing; }

    void setMargin(float newMargin);
    void setSpacing(float newSpacing);

    void setPosition(const sf::Vector2f &pos) override;

    void update() override;
    void draw() override;
};

}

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
    // Layout inner elements
    virtual void layout_impl() = 0;
    // Resize outer body
    virtual void fit_impl() = 0;
public:
    ContainerInterface(Type type, float margin, float spacing);
    ~ContainerInterface() override;

    sf::RectangleShape back;
    float margin = 0.0f;
    float spacing = 0.0f;

    std::vector<Element*> elements;

    std::vector<Element*> querySelector(const std::string& attr);
    std::vector<Element*> recursiveSelector() const;

    void rebuild();

    void push(Element* el);
    void pop(Element* el);

    void makeTransparent();

    void setPosition(const sf::Vector2f &pos) override;

    void update() override;
    void draw() override;
};

}

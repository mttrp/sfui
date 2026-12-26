//
// Created by metatropeas on 11/7/26.
//

#include "ContainerInterface.hpp"

#include "sfui-io.hpp"

namespace sfui {
ContainerInterface::ContainerInterface(Type type, float margin, float spacing)
    : Element(type), margin(margin), spacing(spacing) {
    back.setFillColor(sf::Color(0, 0, 0));
    back.setOutlineColor(sf::Color(64, 64, 64));
    back.setOutlineThickness(-margin / 2.0f);
}

ContainerInterface::~ContainerInterface() {
    for (auto* e : elements) {
        delete e;
    }
}

std::vector<Element *> ContainerInterface::querySelector(const std::string &attr) {
    std::vector<Element*> out;

    if (this->hasAttribute(attr)) {
        out.push_back(this);
    }

    for (auto* e : elements) {
        if (e->isContainer()) {
            auto* c = (ContainerInterface*)e;

            auto res = c->querySelector(attr);
            out.insert(out.end(), res.begin(), res.end());
            continue;
        }

        if (e->hasAttribute(attr)) {
            out.push_back(e);
        }
    }

    return out;
}

std::vector<Element *> ContainerInterface::recursiveSelector() const {
    std::vector<Element*> out;

    for (auto* e : elements) {
        if (e->isContainer()) {
            auto* c = (ContainerInterface*)e;

            auto res = c->recursiveSelector();
            out.insert(out.end(), res.begin(), res.end());
            continue;
        }
        out.push_back(e);
    }

    return out;
}

void ContainerInterface::rebuild() {
    layout();
    fit();

    // TODO: a single change triggers recursive rebuilding of the entire ui what the fuck
    if (parent)
        parent->rebuild();
}

void ContainerInterface::push(Element *el) {
    elements.push_back(el);

    el->parent = this;

    rebuild();
}

void ContainerInterface::pop(Element *el) {
    for (int i = 0; i < elements.size(); i++) {
        if (elements[i] == el) {
            delete el;
            elements.erase(elements.begin() + i);
            break;
        }
    }

    rebuild();
}

void ContainerInterface::makeTransparent() {
    back.setOutlineThickness(0);
    back.setFillColor(sf::Color::Transparent);
}

void ContainerInterface::setMargin(float newMargin) {
    margin = newMargin;
    rebuild();
}

void ContainerInterface::setSpacing(float newSpacing) {
    spacing = newSpacing;
    rebuild();
}

void ContainerInterface::setPosition(const sf::Vector2f &pos) {
    auto delta = pos - back.getPosition();
    bounds.left += delta.x;
    bounds.top += delta.y;
    back.setPosition(pos);
    for (auto* e : elements) {
        e->move(delta);
    }
}

void ContainerInterface::update() {
    if (invisible)
        return;

    // we HAVE to iterate it with indexes because some elements might edit the container elements
    // and then std iterators would invalidate and stuff
    for (int i = 0; i < elements.size(); i++) {
        auto* e = elements[i];
        e->update();
    }
}

void ContainerInterface::draw() {
    if (invisible)
        return;

    io_draw_callback(back);
    for (auto* e : elements) {
        e->draw();
    }
}
}

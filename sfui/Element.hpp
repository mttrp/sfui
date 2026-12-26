//
// Created by metatropeas on 11/7/26.
//

#pragma once
#include <set>
#include <string>
#include <vector>
#include <SFML/Graphics/Rect.hpp>

namespace sfui {
class ContainerInterface;

class Element {
    std::set<std::string> attributes;
protected:
    bool deleteRq = false;

    // Element input is disabled (if it has some)
    bool locked = false;
    // Element is invisible but still takes up place in containers
    bool invisible = false;
    // TODO: not implemented
    // Element is stored in the container but doesn't get processed in any way
    // bool hidden = false;

    virtual void onLocked() {}
    virtual void onUnlocked() {}
public:
    virtual ~Element() = default;

    enum class Type : int32_t {
        TextButton  = 1 << 0,
        IconButton  = 1 << 1,
        HContainer  = 1 << 2,
        VContainer  = 1 << 3,
        Label       = 1 << 4,
        ScrollBar   = 1 << 5,

        any_Container   = HContainer | VContainer,
        any_Button      = TextButton | IconButton,
    } type;

    explicit Element(Type type)
        : type(type) {}

    [[nodiscard]] bool isContainer() const {
        return int(type) & int(Type::any_Container);
    }
    [[nodiscard]] bool isButton() const {
        return int(type) & int(Type::any_Button);
    }

    ContainerInterface* parent = nullptr;

    sf::FloatRect bounds;

    [[nodiscard]] bool hasAttribute(const std::string& attr) const;
    void addAttribute(const std::string& attr);
    void delAttribute(const std::string& attr);

    void lock() {
        if (!locked)
            onLocked();
        locked = true;
    }
    void unlock() {
        if (locked)
            onUnlocked();
        locked = false;
    }

    void setInvisible(bool newInvisible);

    [[nodiscard]] bool isLocked() const { return locked; }
    [[nodiscard]] bool isInvisible() const { return invisible; }

    virtual void setPosition(const sf::Vector2f& pos) = 0;
    void move(const sf::Vector2f& delta) {
        setPosition(getPosition() + delta);
    }

    // not sure if that should be virtual or this implementation is enough
    [[nodiscard]] sf::Vector2f getPosition() const {
        return bounds.getPosition();
    }
    [[nodiscard]] sf::Vector2f getSize() const {
        return bounds.getSize();
    }

    virtual void update() = 0;
    virtual void draw() = 0;
};

void filter_out_by_type(std::vector<Element*>& vec, Element::Type typeToErase);
void filter_by_type(std::vector<Element*>& vec, Element::Type typeToKeep);

}

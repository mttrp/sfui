//
// Created by metatropeas on 11/7/26.
//

#include "Element.hpp"

namespace sfui {
bool Element::hasAttribute(const std::string &attr) const {
    return attributes.count(attr) > 0;
}

void Element::addAttribute(const std::string &attr) {
    attributes.emplace(attr);
}

void Element::delAttribute(const std::string &attr) {
    attributes.erase(attr);
}

void Element::setInvisible(bool newInvisible) {
    invisible = newInvisible;
}

void filter_out_by_type(std::vector<Element *> &vec, Element::Type typeToErase) {
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        if (int((*it)->type) & int(typeToErase)) {
            it = vec.erase(it);
        }
    }
}

void filter_by_type(std::vector<Element *> &vec, Element::Type typeToKeep) {
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        if (int((*it)->type) & int(typeToKeep)) {
            continue;
        }

        it = vec.erase(it);
    }
}
}

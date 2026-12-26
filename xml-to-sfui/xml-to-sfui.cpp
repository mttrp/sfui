//
// Created by metatropeas on 12/26/26.
//

#include "xml-to-sfui.hpp"

#include <cassert>
#include <iostream>

#include "pugixml/pugixml.hpp"
#include "sfui/HContainerElement.hpp"
#include "sfui/IconButton.hpp"
#include "sfui/LabelElement.hpp"
#include "sfui/ScrollBarElement.hpp"
#include "sfui/TextButton.hpp"
#include "sfui/VContainerElement.hpp"

namespace {

int hex_c(const char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

sf::Color hex_to_color(std::string_view hex) {
    sf::Color color = sf::Color::Black;
    if (hex.size() == 7) { // #RRGGBB
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[2]);
        color.g = hex_c(hex[3]) << 4 | hex_c(hex[4]);
        color.b = hex_c(hex[5]) << 4 | hex_c(hex[6]);
    }
    else if (hex.size() == 10 && hex[7] == '_') { // #RRGGBB_AA
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[2]);
        color.g = hex_c(hex[3]) << 4 | hex_c(hex[4]);
        color.b = hex_c(hex[5]) << 4 | hex_c(hex[6]);
        color.a = hex_c(hex[8]) << 4 | hex_c(hex[9]);
    }
    else if (hex.size() == 4) { // #RGB
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[1]);
        color.g = hex_c(hex[2]) << 4 | hex_c(hex[2]);
        color.b = hex_c(hex[3]) << 4 | hex_c(hex[3]);
    }
    else if (hex.size() == 6 && hex[4] == '_') { // #RGB_A
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[1]);
        color.g = hex_c(hex[2]) << 4 | hex_c(hex[2]);
        color.b = hex_c(hex[3]) << 4 | hex_c(hex[3]);
        color.a = hex_c(hex[5]) << 4 | hex_c(hex[5]);
    }
    return color;
}

std::pair<sfui::Element*, std::string> parse_from_node(const pugi::xml_node& node) {
    sfui::Element* el = nullptr;
    std::string name = node.name();
    if (name == "hcont") {
        float margin = node.attribute("margin").as_float(0.0f);
        float spacing = node.attribute("spacing").as_float(0.0f);
        el = new sfui::HContainerElement(margin, spacing);
    }
    else if (name == "vcont") {
        float margin = node.attribute("margin").as_float(0.0f);
        float spacing = node.attribute("spacing").as_float(0.0f);
        el = new sfui::VContainerElement(margin, spacing);
    }
    else if (name == "label") {
        float chSize = node.attribute("chsize").as_float(24.0f);
        std::string color = node.attribute("color").as_string();

        el = new sfui::LabelElement(node.child_value());

        auto* label = (sfui::LabelElement*)el;
        label->setCharacterSize(chSize);
        if (!color.empty())
            label->setFillColor(hex_to_color(color));
    }
    else if (name == "tbtn") {
        float outline = node.attribute("outline").as_float(0.0f);
        el = new sfui::TextButton(node.child_value(), outline);
    }
    else if (name == "ibtn") {
        el = new sfui::IconButton(node.child_value());
    }
    else if (name == "scroll") {
        bool showPercentage = node.attribute("showperc").as_bool(false);
        float def = node.attribute("def").as_float(0.0f);
        auto length = node.child_value();

        el = new sfui::ScrollBarElement(std::stof(length), showPercentage);

        auto* scroll = (sfui::ScrollBarElement*)el;
        scroll->setValue(def);
    }
    else {
        // TODO: this is the most useless debug log ive ever seen
        std::string message = node.path() + ": Invalid SFUI tag";
        return {nullptr, message};
    }

    if (!node.attribute("attrs").empty()) {
        std::string attrs = node.attribute("attrs").as_string();
        size_t sep = attrs.find(';');
        size_t off = 0;
        while (sep != std::string::npos) {
            el->addAttribute(attrs.substr(off, sep - off));
            off = sep + 1;
            sep = attrs.find(';', off);
        }
        if (off != attrs.size() - 1) {
            el->addAttribute(attrs.substr(off));
        }
    }

    if (!el->isContainer()) {
        return {el, ""};
    }

    auto* cont = (sfui::ContainerInterface*)el;

    for (const auto& child : node.children()) {
        auto innerPair = parse_from_node(child);
        if (!innerPair.first) {
            return innerPair;
        }
        cont->push(innerPair.first);
    }

    return {el, ""};
}
}

sfui::ContainerInterface * x2s::parse_from_string(const std::string &xml) {
    pugi::xml_document doc;
    auto res = doc.load_string(xml.c_str());
    if (res.status != pugi::xml_parse_status::status_ok) {
        return nullptr;
    }

    auto node = doc.first_child();

    auto rootPair = parse_from_node(node);
    if (!rootPair.first) {
        std::cerr << "x2s::parse_from_string failed: " << rootPair.second << std::endl;
        return nullptr;
    }

    auto* root = rootPair.first;

    if (!root->isContainer())
        return nullptr;
    return (sfui::ContainerInterface*)root;
}

sfui::ContainerInterface * x2s::parse_from_file(const std::string &path) {
    pugi::xml_document doc;
    auto res = doc.load_file(path.c_str());
    if (res.status != pugi::xml_parse_status::status_ok) {
        return nullptr;
    }

    auto node = doc.first_child();

    auto rootPair = parse_from_node(node);
    if (!rootPair.first) {
        std::cerr << "x2s::parse_from_file failed: " << rootPair.second << std::endl;
        return nullptr;
    }

    auto* root = rootPair.first;

    if (!root->isContainer())
        return nullptr;
    return (sfui::ContainerInterface*)root;
}

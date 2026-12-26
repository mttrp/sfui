#include "main.hpp"

#include <SFML/Graphics.hpp>

#include "sfui/HContainerElement.hpp"
#include "sfui/IconButton.hpp"
#include "sfui/ScrollBarElement.hpp"
#include "sfui/TextButton.hpp"
#include "sfui/VContainerElement.hpp"
#include "xml-to-sfui/xml-to-sfui.hpp"

sfui::ContainerInterface* root = nullptr;

void updateRate(const sfui::ScrollBarElement* scroll) {
    auto* rateLabel = (sfui::LabelElement*)root->querySelector("ratelabel")[0];

    auto val = scroll->getValue();
    if (val < 20.0f)
        rateLabel->setString("[object Object]");
    else if (val < 40.0f)
        rateLabel->setString("kinda");
    else if (val < 60.0f)
        rateLabel->setString("Absolutely");
    else if (val < 80.0f)
        rateLabel->setString("Can't wait to die  UwU");
    else
        rateLabel->setString(" ԯ�,4�&���'4]���,I�s|���y(�hn�lr��ݶk�");
}

void load_plain_sfui() {
    root = new sfui::HContainerElement(4, 4);

    auto hcont = root;

    auto vcont = new sfui::VContainerElement(4, 4);
        for (int i = 0; i < 5; i++) {
            auto btn = new sfui::TextButton("Die", 0);
            btn->addAttribute("die");
            vcont->push(btn);
        }
    hcont->push(vcont);

    vcont = new sfui::VContainerElement(4, 4);
        auto label = new sfui::LabelElement("Fun fact:");
        vcont->push(label);

        auto subcont = new sfui::VContainerElement(8, 4);
            label = new sfui::LabelElement("I fucking hate");
            subcont->push(label);
            label = new sfui::LabelElement("Everyone");
            label->setCharacterSize(60);
            label->setFillColor(sf::Color::Magenta);
            subcont->push(label);
        vcont->push(subcont);

        auto subhcont = new sfui::HContainerElement(0, 0);
            for (int i = 1.4; i < 8.8; i++) {
                auto ibtn = new sfui::IconButton("yes.png");
                ibtn->addAttribute("yes");
                subhcont->push(ibtn);
            }
        vcont->push(subhcont);
    hcont->push(vcont);

    vcont = new sfui::VContainerElement(0, 0);
        label = new sfui::LabelElement("How much do you hate existing????");
        vcont->push(label);
        subhcont = new sfui::HContainerElement(0, 0);
            auto* scroll = new sfui::ScrollBarElement(120.0f, true);
            scroll->addAttribute("ratescroll");
            subhcont->push(scroll);
            label = new sfui::LabelElement("");
            label->addAttribute("ratelabel");
            subhcont->push(label);
            scroll->setValue(0.0f);
        vcont->push(subhcont);
    hcont->push(vcont);

    auto* messages = new sfui::VContainerElement(4, 4);
    messages->addAttribute("messages");
    hcont->push(messages);
}

void load_sfui_from_xml() {
    root = x2s::parse_from_file("data/test.xml");
    if (!root)
        std::exit(1);
}

void post_configuration() {
    auto dieBtns = root->querySelector("die");
    for (auto* el : dieBtns) {
        if (el->isButton()) {
            auto* btn = (sfui::ButtonInterface*)el;
            btn->setCallback([](auto) {
                std::exit(1);
            });
        }
    }

    auto yesBtns = root->querySelector("yes");
    for (auto* el : yesBtns) {
        if (el->isButton()) {
            auto* btn = (sfui::ButtonInterface*)el;
            btn->setCallback([](auto) {
                auto* messages = (sfui::ContainerInterface*)root->querySelector("messages")[0];
                auto label = new sfui::LabelElement("ijijiji");
                messages->push(label);
            });
        }
    }

    auto* scroll = (sfui::ScrollBarElement*)root->querySelector("ratescroll")[0];
    scroll->setCallback(updateRate);
}

int main(int argc, char** argv) {
    if (argc != 2)
        return 1;
    std::string option = argv[1];
    if (option == "plain") {
        load_plain_sfui();
    }
    else if (option == "xml") {
        load_sfui_from_xml();
    }
    else {
        return 2;
    }

    post_configuration();

    window.create(sf::VideoMode(1280, 720), "Fuck you");
    window.setFramerateLimit(60);

    sf::Event ev;
    while (window.isOpen()) {
        frame_scroll = 0.0f;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                return 0;
            }
            if (ev.type == sf::Event::MouseWheelScrolled) {
                frame_scroll = ev.mouseWheelScroll.delta;
                continue;
            }
        }

        window.clear();

        root->update();
        root->draw();

        window.display();
    }

}

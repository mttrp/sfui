#include "main.hpp"

#include <SFML/Graphics.hpp>

#include "sfui/HContainerElement.hpp"
#include "sfui/IconButton.hpp"
#include "sfui/ScrollBarElement.hpp"
#include "sfui/TextButton.hpp"
#include "sfui/VContainerElement.hpp"

int main() {
    window.create(sf::VideoMode(1280, 720), "Fuck you");
    window.setFramerateLimit(60);

    sfui::ContainerInterface* root = new sfui::HContainerElement(4, 4);

    auto* messages = new sfui::VContainerElement(4, 4);

    auto hcont = root;
        auto vcont = new sfui::VContainerElement(4, 4);
        for (int i = 0; i < 5; i++) {
            auto btn = new sfui::TextButton("Die", 0);
            btn->callback = [](auto){exit(1);};
            vcont->push(btn);
        }
    hcont->push(vcont);

    // gives me an idea about creating templates of these guis from xml format or something like that
    vcont = new sfui::VContainerElement(4, 4);
        auto label = new sfui::LabelElement("Fun fact:");
        vcont->push(label);

        auto subcont = new sfui::VContainerElement(8, 4);
            label = new sfui::LabelElement("I fucking hate");
            subcont->push(label);
            label = new sfui::LabelElement("EVERYONE");
            label->setFillColor(sf::Color::Magenta);
            subcont->push(label);
        vcont->push(subcont);

        auto subhcont = new sfui::HContainerElement(0, 0);
            for (int i = 1.4; i < 8.8; i++) {
                auto ibtn = new sfui::IconButton("yes.png");
                ibtn->callback = [messages, root](sfui::ButtonInterface* self) {
                    auto label = new sfui::LabelElement("ijijiji");
                    messages->push(label);
                    self->lock();
                    root->rebuild(); // yeah i know
                };
                subhcont->push(ibtn);
            }
        vcont->push(subhcont);
    hcont->push(vcont);

    root->push(messages);

    sf::Event ev;
    while (window.isOpen()) {
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                return 0;
            }
        }

        window.clear();

        root->update();
        root->draw();

        window.display();
    }

}

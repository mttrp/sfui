#include "main.hpp"

#include <SFML/Graphics.hpp>

#include "sfui/HContainerElement.hpp"
#include "sfui/IconButton.hpp"
#include "sfui/ScrollBarElement.hpp"
#include "sfui/TextButton.hpp"
#include "sfui/VContainerElement.hpp"

sfui::LabelElement* rateLabel = nullptr;

void updateRate(const sfui::ScrollBarElement* scroll) {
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
            label = new sfui::LabelElement("Everyone");
            label->setCharacterSize(60);
            label->setFillColor(sf::Color::Magenta);
            subcont->push(label);
        vcont->push(subcont);

        auto subhcont = new sfui::HContainerElement(0, 0);
            for (int i = 1.4; i < 8.8; i++) {
                auto ibtn = new sfui::IconButton("yes.png");
                ibtn->callback = [messages, root](sfui::ButtonInterface* self) {
                    auto label = new sfui::LabelElement("ijijiji");
                    messages->push(label);
                };
                subhcont->push(ibtn);
            }
        vcont->push(subhcont);
    hcont->push(vcont);

    vcont = new sfui::VContainerElement(0, 0);
        label = new sfui::LabelElement("How much do you hate existing????");
        vcont->push(label);
        subhcont = new sfui::HContainerElement(0, 0);
            auto* scroll = new sfui::ScrollBarElement(120.0f, true);
            subhcont->push(scroll);
            rateLabel = new sfui::LabelElement("");
            scroll->setCallback(updateRate);
            subhcont->push(rateLabel);
            scroll->setValue(0.0f);
        vcont->push(subhcont);
    hcont->push(vcont);

    root->push(messages);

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

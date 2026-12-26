//
// Created by metatropeas on 11/7/26.
//

#pragma once
#include "ContainerInterface.hpp"
#include "Element.hpp"

namespace sfui {

class HContainerElement : public ContainerInterface {
public:
    explicit HContainerElement(float margin, float spacing)
        : ContainerInterface(Type::HContainer, margin, spacing) {}

    void layout_impl() override;
    void fit_impl() override;
};

}

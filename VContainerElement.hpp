//
// Created by metatropeas on 11/7/26.
//

#pragma once
#include "ContainerInterface.hpp"
#include "Element.hpp"

namespace sfui {

class VContainerElement : public ContainerInterface {
public:
    explicit VContainerElement(float margin, float spacing)
        : ContainerInterface(Type::VContainer, margin, spacing) {}

    void layout_impl() override;
    void fit_impl() override;
};

} // sfui

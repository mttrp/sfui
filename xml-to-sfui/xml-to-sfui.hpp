//
// Created by metatropeas on 12/26/26.
//

#pragma once
#include "sfui/ContainerInterface.hpp"

namespace x2s {

sfui::ContainerInterface* parse_from_string(const std::string& xml);
sfui::ContainerInterface* parse_from_file(const std::string& path);

}

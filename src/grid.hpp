#pragma once
#include <random>

#include "configuration.hpp"

std::vector<std::vector<short>> filledGrid(const int fill=0);
std::vector<std::vector<short>> randomGrid(const float aliveRatio=0.5);
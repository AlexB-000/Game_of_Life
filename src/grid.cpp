#include "grid.hpp"

std::vector<std::vector<short>> filledGrid(const int fill){
    std::vector<std::vector<short>> grid (conf::lines, std::vector<short>(conf::columns, fill)) ;
    return grid;
}

std::vector<std::vector<short>> randomGrid(const float aliveRatio){
    std::vector<std::vector<short>> grid (conf::lines, std::vector<short>(conf::columns, 0)) ;

    //random numbers generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(0, 1);

    for (uint32_t i = 0; i < conf::lines; i++){
        for (uint32_t j = 0; j < conf::columns; j++){
            // Randomly set cells to alive (1) or dead (0)
            grid[i][j] = dis(gen) < aliveRatio ? 1 : 0; // 50% chance of being alive
        }
    }
    return grid;
}
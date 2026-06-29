#pragma once
#include <vector>
#include "grid.hpp"

struct Game {
    std::vector<std::vector<short>> grid = filledGrid();

    void step(){
        std::vector<std::vector<short>> newGrid (conf::lines, std::vector<short>(conf::columns, 0)) ;

        for (uint32_t i = 0; i < conf::lines; i++){
            for (uint32_t j = 0; j < conf::columns; j++){
                int neighbors = 0;
                for (short x = -1; x <= 1; x++){
                    for (short y = -1; y <= 1; y++){
                        if (x == 0 && y == 0) continue; //skip the cell itself

                        int ni = i + x;
                        int nj = j + y;

                        // Check if the neighbor is within bounds
                        if (!(ni < 0 || ni >= conf::lines || nj < 0 || nj >= conf::columns)){
                            // Count the neighbor if it's alive
                            neighbors += grid[ni][nj];
                        } else if (conf::cyclic){
                            if (ni < 0) ni += conf::lines;
                            if (ni >= conf::lines) ni -= conf::lines;

                            if (nj < 0) nj += conf::columns;
                            if (nj >= conf::columns) nj -= conf::columns;
                            
                            neighbors += grid[ni][nj];
                        }
                    }
                }
                
                if (grid[i][j]){
                    // Cell is alive
                    if ( neighbors == 2 || neighbors == 3 ) newGrid[i][j] = 1; // Cell stays alive
                }
                else{
                    // Cell is dead
                    if (neighbors == 3) newGrid[i][j] = 1; // Cell becomes alive
                }
            }
        }
        grid = newGrid;
    }
};
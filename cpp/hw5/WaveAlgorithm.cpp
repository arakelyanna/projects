#include <iostream>
#include <vector>
#include <queue>
#include "../queue/Queue.h"


using Grid = std::vector<std::vector<int>>;


Grid WaveAlgorithm(const Grid& grid){
    Grid result = grid;
    std::queue<std::array<int, 2>> q;
    int path_length = 0;
    int width = grid[0].size();
    int height = grid.size();
    int curr = 1;
    result[0][0] = 0;

    q.push({0, 0});
    for  (int i = 0, j= 0; !q.empty(), i < height, j < width; )
    {
        for (int s = -1; s < 2; s++)
        {
            for (int h = 0; h < 2; h++)
            {
                if ( (i+s) >= height || (i+s) < 0 || (j+h) >= width || (j+h) < 0 ) continue;
                
                if (grid[i+s][j+h] != -1) {
                    q.push({i+s, j+h});
                    
                }
            }
            
        }
        std::cout << q.front()[0] << ',' << q.front()[1] << '\n';
        int prev_i = q.front()[0];
        int prev_j = q.front()[1];
        q.pop();

        i=q.front()[0];
        j=q.front()[1];

        result[i][j] = result[prev_i][prev_j] + 1;
        q.pop();
        i=q.front()[0];
        j=q.front()[1];
        
    }

    // for (int i = 0; i < height; i++)
    // {
    //     for (int j = 0; j < width; ++j)
    //     {
    //         if (grid[i][j] != -1)
    //             q.push({i, j});
            
    //         for (int s = -1; s < 2; s++)
    //         {
    //             for (int h = 0; h < 2; h++)
    //             {
    //                 if ( (i+s) > height || (i+s) < 0 || (j+h) > width || (j+h) < 0 ) continue;

    //                 if (grid[i+s][j+h] != -1) {
    //                     q.push({i+s, j+h});
                    
    //                 }
    //             }
                
    //         }
            
            


    //     }
    //     std::cout << '\n';
    // }
    


    return result;
}


int main(){
    Grid pond = {
        {1, 0, -1, 0},
        {-1, 0, 0, 0},
        {0, 0, -1, -1},
        {1, 0, 0, 0},
    }, result;
    
    result = WaveAlgorithm(pond);
    for (size_t i = 0; i < pond.size(); i++)
    {
        for (size_t j = 0; j < pond[0].size(); ++j)
        {
            std::cout << result[i][j] << ' ';
        }
        std::cout << '\n';
    }
    

    return 0;
}
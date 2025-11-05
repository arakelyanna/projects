#include <iostream>
#include <vector>
#include <queue>
#include "../queue/Queue.h"


using Grid = std::vector<std::vector<int>>;


Grid WaveAlgorithm(const Grid& grid){
    std::array<int, 4> dx = {-1, 1, 0, 0};
    std::array<int, 4> dy = {0, 0, 1, -1};
    const int m = grid.size();
    const int n = grid[0].size();

    std::vector<std::vector<int>> result(m, std::vector<int>(n, -1));

    LinkedQueue<std::array<int, 2>> q;

    q.enqueue({0, 0});
    result[0][0] = 0;

    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.dequeue();
        for (int i = 0; i < 4; i++)
        {
            int nx=x+dx[i];
            int ny=y+dy[i];
            if (nx >= 0 && nx<m && ny >=0 && ny<n && grid[nx][ny]==0 && result[nx][ny] == -1)
            {
                result[nx][ny] = result[x][y] + 1;
                q.enqueue({nx, ny});

            }
            
        }
    }
    

    return result;
}


int main(){
    Grid pond = {
        { 0, 0, -1, 0},
        {-1, 0, 0, 0},
        {0, 0, -1, -1},
        {-1, 0, 0, 0},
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
#include "MindMap.h"

int main(){
    MindMap& board = MindMap::create("Topic");
    board.editText("abdul")
        .setColor("black")
        .setSize(12);
    return 0;
}
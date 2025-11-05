#include "MindMapNode.h"
#include <iostream>
#include <algorithm>
void obj::BranchNode::add(std::unique_ptr<obj::MindMapNode> node)  {
    branch.push_back(std::move(node));
}

void obj::BranchNode::remove(std::unique_ptr<obj::MindMapNode> node) {
    auto it = std::find(branch.begin(), branch.end(), &node);
    if (it != branch.end()) {
        branch.erase(it);
    }
}

void obj::BranchNode::display() {
    std::cout << text.getValue() << '\n';
    for (size_t i = 0; i < branch.size(); i++)
    {
        branch[i]->display();
    }
}

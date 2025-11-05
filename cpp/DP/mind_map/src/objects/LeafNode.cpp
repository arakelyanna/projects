#include "MindMapNode.h"
#include <iostream>
#include <algorithm>

void obj::LeafNode::add(std::unique_ptr<obj::MindMapNode> node)  {
    // ????
}

void obj::LeafNode::remove(std::unique_ptr<obj::MindMapNode> node) {
    // ??
}


void obj::LeafNode::display() {
    std::cout << text.getValue() << '\n';
}

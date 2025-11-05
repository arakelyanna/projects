#pragma once
#include <string>
#include <vector>
#include "../objects/MindMapNode.h"


class MindMap {
private:
    MindMap(const std::string&);
public:
    static MindMap& create(const std::string& topic);
    obj::Text& editText(const std::string& text) {
        return mp->search(text)->getText();
    }
    void addBranch(const std::string& name) {
        std::unique_ptr<obj::MindMapNode> newBranch = std::make_unique<obj::BranchNode>();
        mp->add(std::move(newBranch));
    }
    
    void save(const std::string& fileName = "mand_map.txt"); // later
private:
    std::unique_ptr<obj::MindMapNode> mp;
};
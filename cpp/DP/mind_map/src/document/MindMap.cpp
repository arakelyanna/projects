#include "MindMap.h"

MindMap::MindMap(const std::string& text) {
    if (!mp)
        mp = std::make_unique<obj::BranchNode>();
    

}

MindMap& MindMap::create(const std::string& topic){
    static MindMap instance(topic);
    return instance;
}


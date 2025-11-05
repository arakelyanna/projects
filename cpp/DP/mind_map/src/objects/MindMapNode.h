#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Text.h"

namespace obj {
    
    class MindMapNode {
    public:
        Text& setValue(const std::string& val){
            return text.setValue(val);
        }

        Text& setStyle(const std::string& val){
            return text.setStyle(val);
        }
        
        Text& setColor(const std::string& val){
            return text.setColor(val);
        }
        Text& setSize(size_t val){
            return text.setSize(val);
        }
        std::string getValue(){
            return text.getValue();
        }
        std::string getStyle(){
            return text.getStyle();
        }
        std::string& getColor(){
            return text.getColor();
        }
        Text& getText(){
            return this->text;
        }
        virtual void add(std::unique_ptr<MindMapNode>) = 0;
        virtual void remove(std::unique_ptr<MindMapNode>) = 0;
        virtual void display() = 0;
        virtual MindMapNode* search(const std::string& val){}

    protected:
        Text text;
    };

    class BranchNode: public MindMapNode {
    public:
        void add(std::unique_ptr<MindMapNode>) override;
        void remove(std::unique_ptr<MindMapNode>) override;
        void display() override;

        MindMapNode* search(const std::string& val) override {
            for (auto & i : branch)
                if (i->getValue() == val)
                    return i.get();
            return nullptr;    
        }
    private:
        std::vector<std::unique_ptr<MindMapNode>> branch;
    };

    class LeafNode: public MindMapNode {
    public:
        void add(std::unique_ptr<MindMapNode>) override;
        void remove(std::unique_ptr<MindMapNode>) override;
        void display() override;
    private:
        using MindMapNode::search;
    };
}
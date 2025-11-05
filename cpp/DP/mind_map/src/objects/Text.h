#pragma once
#include <string>

namespace obj {
    class Text
    {
    public:
        Text& setValue(const std::string& val){
            value = val;
            return *this;
        }

        Text& setStyle(const std::string& val){
            style = val;
            return *this;
        }
        
        Text& setColor(const std::string& val){
            color = val;
            return *this;
        }

        std::string getValue(){
            return value;
        }
        std::string getStyle(){
            return style;
        }
        std::string& getColor(){
            return color;
        }
        Text& setSize(size_t val){
            if (val > 64) size = 64;
            else if (val < 12) size = 12;
            
            size = val;
        }

        Text& operator=(const Text& other) {
            value = other.value;
            style = other.style;
            size = other.size;
            color = other.color;
        }
    protected:
        std::string value;
        std::string style;
        std::string color;
        size_t size;
    };
    
}
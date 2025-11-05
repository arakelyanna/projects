#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <unordered_map>

class Parser {
public:
    Parser() = default;
    Parser(const std::string& file):file(file) { }
    virtual void parse() const = 0;
    virtual ~Parser(){}
protected:
    std::string file;
};

class JsonParser: public Parser{
public:
    JsonParser(std:: string file) : Parser(file){}
    virtual void parse() const {
        std::cout << file << " parsed to JSON\n";
    }

};

class XMLParser: public Parser{
public:
    XMLParser(std:: string file) : Parser(file){}
    virtual void parse() const {
        std::cout << file << " parsed to XML\n";
    }

};

class ParserFactory
{
private:
    std::unordered_map<std::string, std::unique_ptr<Parser>> parser;
public:
    ParserFactory(std::string file){
        parser["json"] = std::unique_ptr<JsonParser>(new JsonParser(file));
        parser["xml"] = std::unique_ptr<XMLParser>(new XMLParser(file));
    }
    void parse(std::string type){
        auto it = parser.find(type);
        if (it != parser.end())
        {
            parser[type]->parse();
        }
        else
            throw std::runtime_error("no such type");
        
    }
};


struct InnerParser
{
private:
    InnerParser(std::string file) : file(file) {}
    struct InnerParserFactory{
    private:
        InnerParserFactory() {}
    public:
        static void jsonParser(std::string filename){
            std::cout << "jsonParser\n file=" << filename;
        }    
        static void xmlParser(std::string filename){
            std::cout << "xmlParser\n file="<<filename;
        }
    };
public:
    std::string file;
    static InnerParserFactory factory;
};

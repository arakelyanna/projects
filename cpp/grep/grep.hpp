#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <regex>
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string RESET = "\033[0m";

class grep{
    struct Options {
        bool ignore = false;           //-i
        bool invert = false;           //-v
        bool ERE = false;              //-E
        bool line_number = false;      //-n
        bool only_filenames = false;   //-l
        bool no_filename = false;      //-h
        bool count = false;            //-c
        std::vector<std::string> patterns;
        std::string filename;
    };

    Options options;
public:
    explicit grep(int argc, char* argv[]){
        parseArgs(argc, argv);
        
    }
    void search(){
        searchFile(options.filename);
    }

    void printUsage() {
        std::cout << "Usage: grep <options> <pattern> <files>" << std::endl;
        std::cout << "Example: grep \"hello\" input.txt" << std::endl;
        std::cout << "Options:" << std::endl;
        std::cout << "  -i    Ignore case distinctions" << std::endl;
        std::cout << "  -v    Print out all the lines that do not matches the pattern" << std::endl;
        std::cout << "  -E    Use extended regular expressions" << std::endl;
        std::cout << "  -n    Display the matched lines and their line numbers" << std::endl;
        std::cout << "  -l    Display the filenames only" << std::endl;
        std::cout << "  -h    Display the matched lines, but do not display the filename" << std::endl;
        std::cout << "  -c    Count matching lines" << std::endl;
    }
private:
    void parseArgs(int argc, char* argv[]){
        if (argc == 2 && std::string(argv[argc - 1]) == "-help"){
            printUsage(); exit(0);
        }
        int count = 1;
        while(count < argc && argv[count][0] == '-'){
            switch (argv[count][1])
            {
            case 'i':
                options.ignore = 1;
                break;
            case 'v':
                options.invert = 1;
                break;
            case 'E':
                options.ERE = 1;
                break;
            case 'n':
                options.line_number = 1;
                break;
            case 'l':
                options.only_filenames = 1;
                break;
            case 'h':
                options.no_filename = 1;
                break;
            case 'c':
                options.count = 1;
                break;
            
            default:
                std::cerr << "Invalid option: " << argv[count] << std::endl;
                printUsage();
                break;
            }
            count++;
        }

        if(count >= argc){
            std::cerr << "Missing pattern" << std::endl;
			printUsage();
			return;        
        }
        else {
            options.patterns.push_back(argv[count++]);
        }

        if(count >= argc){
            std::cerr << "Missing filename" << std::endl;
			printUsage();
			return;
        }else{
            options.filename = argv[argc-1];
        }

    }

    std::string parsePattern(const std::string& pattern){
        if(!options.ERE){
            std::string result = pattern;
            const char* specials = "+?*{}()";
            for (size_t i = 0; i < result.size(); i++)
            {
                if(result[i] == '\\'){
                    if(result[++i]=='\\'){
                        i--;
                        result.erase(i, 2);
                    }
                    else
                    {
                        i--;
                        result.erase(i, 1);
                    }
                    
                }
                for (const char* c = specials; *c != '\0' ; c++)
                {
                    if(result[i] == *c){
                        result.insert(i, "\\"); i++; break;
                    }
                }
            }
            
            return result;
        }
        return pattern;
    }
    void searchFile(std::string filename){
        std::ifstream file(filename);

        if(!file){
            std::cerr<<"File " << filename << " not found\n";
            return;
        }

        std::string line;
        std::regex::flag_type flag = std::regex::ECMAScript;

        if(options.ignore){
            flag |= std::regex::icase;
        }

        std::vector<std::regex> regexPatterns;
        
        for (const std::string& pattern : options.patterns)
        {
            std::string parsedPattern = parsePattern(pattern);
            try
            {
                regexPatterns.emplace_back(parsedPattern, flag);
            }
            catch(const std::regex_error& e)
            {
                std::cerr << "Invalid regex pattern: " << parsedPattern << std::endl;
            }
            
        }
        
        int lineNum = 1, matchedCount = 0;

        while (std::getline(file, line))
        {
            bool isMatch = false;
            const std::regex *matchedPattern = nullptr;

            for (const auto& regex_pattern : regexPatterns)
            {
                if(std::regex_search(line, regex_pattern)){
                    isMatch = true;
                    matchedPattern = &regex_pattern;
                    break;
                }
            }
            if (options.invert) {
                isMatch = !isMatch;
            }

            if (isMatch) {
                matchedCount++;
                if(!options.only_filenames && !options.count){
                    if (options.no_filename && !options.line_number && !options.count)
                    {
                        std::cout << GREEN << filename << " : ";
                        
                    }   
                    else if (options.line_number)
                    {
                        std::cout << GREEN << lineNum <<  " : " << RESET << " ";
                    }

                    if(matchedPattern && !options.count){
                        std::cout << highlightPrint(line, *matchedPattern) << '\n';    
                    }
                    else {
                        std::cout << line << '\n';
                    }
                    
                }

            }
            lineNum++;
        }
        if (options.count)
        {
            std::cout << matchedCount << std::endl;
        }
        
        if (options.only_filenames) {
            std::cout << GREEN << filename << std::endl;
        }
        
    }
    std::string highlightPrint(const std::string& line, const std::regex& matchedPattern){
        std::string result = line;
        std::smatch match;
        std::string::const_iterator starting(line.cbegin());
        
        while(std::regex_search(starting, line.cend(), match, matchedPattern)){
            int pos = starting-line.cbegin();
            result.insert(pos+match.length()+match.position(), RESET);
            result.insert(pos+match.position(), RED);
            starting = match.suffix().first;
        }

        return result;
    }
};
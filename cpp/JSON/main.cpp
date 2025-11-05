#include "json.h"

int main() {
	try
	{
		std::string path = R"(C:\Users\HP\Desktop\synopsys\cpp\json_example.json)";
		std::string file_str = json::read_file(path);

		JSON_Parser obj(file_str);
		json::Object parsed_object = obj.parse();
		for (auto it = parsed_object.begin(); it != parsed_object.end(); it++) {
			std::cout << it->first << " : " << it->second << std::endl;
		}
		
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what();
	}
	
	
	return 0;
}
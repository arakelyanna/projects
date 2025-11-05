#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <variant>
#include <stdexcept>
#include <cctype>
#include <sstream>
#include <fstream>


namespace json {
	std::string read_file(std::string path) {
		std::fstream file(path);
		if (!file.is_open()) {
			throw std::runtime_error("Failed to open the file: " + path);
		}
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	struct Value;
	using Object = std::map<std::string, Value>;
	using Array = std::vector<Value>;
	struct Value {
		std::variant<std::monostate, std::string, Object, Array, bool, double> data;

		Value() : data(std::monostate()) {}
		Value(const std::string& s) : data(s) {}
		Value(const char* c) : data(std::string(c)) {}
		Value(const Object& o) : data(o) {}
		Value(const Array& a) : data(a) {}
		Value(const bool b) : data(b) {}
		Value(const double& n) : data(n) {}


		bool is_null() const { return std::holds_alternative<std::monostate>(data); }
		bool is_string() const { return std::holds_alternative<std::string>(data); }
		bool is_object() const { return std::holds_alternative<Object>(data); }
		bool is_array() const { return std::holds_alternative<Array>(data); }
		bool is_bool() const { return std::holds_alternative<bool>(data); }
		bool is_number() const { return std::holds_alternative<double>(data); }

		bool as_bool() {
			if (!is_bool()) throw std::runtime_error("not a boolean");
			return std::get<bool>(data);
		}

		double as_number() {
			if (!is_number()) throw std::runtime_error("not a number");
			return std::get<double>(data);
		}

		Array& as_array() {
			if (!is_array()) throw std::runtime_error("not an array");
			return std::get<Array>(data);
		}

		Object& as_object() {
			if (!is_object()) throw std::runtime_error("not an object");
			return std::get<Object>(data);
		}

		std::string& as_string() {
			if (!is_string()) throw std::runtime_error("not a string");
			return std::get<std::string>(data);
		}

		const Array& as_array() const {
			if (!is_array()) throw std::runtime_error("not an array");
			return std::get<Array>(data);
		}

		const Object& as_object() const {
			if (!is_object()) throw std::runtime_error("not an object");
			return std::get<Object>(data);
		}

		const std::string& as_string() const {
			if (!is_string()) throw std::runtime_error("not a string");
			return std::get<std::string>(data);
		}

	};

	std::ostream& operator<<(std::ostream& os, const Value& value) {
		if (value.is_string()) {
			os << value.as_string();
		}
		else if (value.is_null()) {
			os << "null";
		}
		else if (value.is_bool()) {
			os << value.is_bool();
		}
		else if (value.is_number()) {
			os << value.is_number();
		}
		else if (value.is_array()) {
			json::Array arr = value.as_array();
			os << "[ ";
			for (size_t i = 0; i < arr.size(); ++i)
			{
				if (i != 0) os << ", ";

				os << arr[i];
			}
			os << " ]";
		}
		else if (value.is_object()) {
			json::Object obj = value.as_object();
			os << "{ ";
			for (auto it = obj.begin(); it != obj.end(); it++) {
				if (it != obj.begin()) os << ", \n\t";
				os << '"' << it->first << "\" : " << it->second;
			}
			os << " }";
		}
		else throw std::runtime_error("unknown value");


		return os;
	}

	enum class TokenType {
		LBrace,     // {
		RBrace,     // }
		LBracket,   // [
		RBracket,   // ]
		Colon,      // :
		Comma,      // ,
		String,
		Number,
		Boolean,
		Null,
		Eof
	};

	struct Token {
		TokenType type;
		std::string text_value;
	};

	class Tokenizer {
	public:
		explicit Tokenizer(const std::string& input_str) : input(input_str), position(0){}

		std::vector<Token> tokens() {
			skip_spaces();
			std::vector<Token> tokens;

			while (position < input.size()) {
				
				char c = input[position];

				switch (c)
				{
				case '{': position++; tokens.push_back({ TokenType::LBrace, "{" }); break;
				case '}': position++; tokens.push_back({ TokenType::RBrace, "}" }); break;
				case '[': position++; tokens.push_back({ TokenType::LBracket, "[" }); break;
				case ']': position++; tokens.push_back({ TokenType::RBracket, "]" }); break;
				case ':': position++; tokens.push_back({ TokenType::Colon, ":" }); break;
				case ',': position++; tokens.push_back({ TokenType::Comma, "," }); break;
				case '"': position++; tokens.push_back(read_string()); break;
				case 't':  case 'f': tokens.push_back(read_bool()); break;
				case 'n': tokens.push_back(read_null()); break;
				case ' ': position++; break; case '\t':position++; break; case '\n': position++; break;
				default:
					if (isdigit(c) || c == '-')
						tokens.push_back(read_number());
					else
						throw std::runtime_error("unexpected character: " + std::string(1, c) + " hah");
					break;
				}
			}
			tokens.push_back({ TokenType::Eof, "" });
			return tokens;
		}
		/*Token next_token() {
			skip_spaces();
			
			if (position >= input.size()) {
				return { TokenType::Eof, "" };
			}

			char c = input[position];

			switch (c)
			{
			case '{': position++; return { TokenType::LBrace, "{" }; break;
			case '}': position++; return { TokenType::RBrace, "}" }; break;
			case '[': position++; return { TokenType::LBracket, "[" }; break;
			case ']': position++; return { TokenType::RBracket, "]" }; break;
			case ':': position++; return { TokenType::Colon, ":" }; break;
			case ',': position++; return { TokenType::Comma, "," }; break;
			case '"': position++; return read_string(); break;
			case 't': case 'f': return read_bool(); break;
			case 'n': return read_null(); break;
			case ' ': position++; break; case '\t':position++; break; case '\n': position++; break;
			default:
				if (isdigit(c) || c == '-')
					return read_number();
				else
					throw std::runtime_error("unexpected character: " + std::string(1, c) + "char");
				break;
			}
			
		}*/

		size_t current_pos() {
			return position;
		}
	private:
		const std::string& input;
		size_t position = 0;

		void skip_spaces() {
			if (position < input.size() && (std::isspace(input[position]) || input[position] == '\n' || input[position] == '\t')) {
				position++;
			}
		}

		Token read_null() {
			if (input.substr(position, 4) == "null") {
				position += 4;
				return { TokenType::Null, "null" };
			}
			else
				throw std::runtime_error("invalid token in null");
		}

		Token read_bool() {
			if (input.substr(position, 4) == "true") {
				position += 4;
				return { TokenType::Boolean, "true" };
			}
			else if (input.substr(position, 5) == "false") {
				position += 5;
				return { TokenType::Boolean, "false" };
			}
			else
				throw std::runtime_error("invalid token in bool");
		}


		Token read_string() {
			std::string str;

			while (position < input.size() && input[position] != '"')
			{
				if (input[position] == '\\') {
					++position;

					switch (input[position])
					{
					case '"': str += '"'; break;
					case '\\': str += '\\'; break;
					case 'n': str += '\n'; break;
					case 't': str += '\t'; break;
					case 'b': str += '\b'; break;
					case 'f': str += '\f'; break;
					case 'r': str += '\r'; break;
					default: throw std::runtime_error("Invalid escape sequence");
					}
				}
				else {
					str += input[position];
				}
				++position;
			}

			if (position >= input.size() || input[position] != '"') {
				throw std::runtime_error("Unterminated string literal");
			}
			++position;
			return { TokenType::String, str };
		}

		Token read_number() {
			size_t start = position;

			if (input[position] == '-')
			{
				++position;
			}

			while (position < input.size() && isdigit(input[position]))
			{
				++position;
			}

			if (position < input.size() && input[position] == '.') {
				++position;
				while (position < input.size() && isdigit(input[position])) {
					++position;
				}
			}

			if (position < input.size() && (input[position] == 'e' || input[position] == 'E')) {
				position++;
				if (position < input.size() && (input[position] == '-' || input[position] == '+'))
				{
					position++;
				}
				while (position < input.size() && isdigit(input[position])) {
					++position;
				}
			}


			return { TokenType::Number, input.substr(start, position - start) };
		}
	};

	
}

using Iterator = std::vector<json::Token>::iterator;

class JSON_Parser {
public:
	JSON_Parser(const std::string& input) : tokenizer(input) {
		tokens = tokenizer.tokens();
	}

	json::Object parse() {
		Iterator tok = tokens.begin();
		json::Value parsed = parse_value(tok);
		if (!parsed.is_object()) {
			throw std::runtime_error("the parsed value is not an objcet");
		}
		return parsed.as_object();
	}
	void print_() {
		json::Object parsed = parse();
		std::cout << parsed << std::endl;
	}
private:
	json::Tokenizer tokenizer;
	std::vector<json::Token> tokens;


	void consume(json::TokenType typeName, Iterator& tok) {
		if (tok->type == typeName) {
			tok++;
		}
		else
		{
			throw std::runtime_error("Unexcepted type of token");
		}

	}

	json::Value parse_value(Iterator& tok) {
		while (tok != tokens.end())
		{
			switch (tok->type)
			{
			case json::TokenType::LBrace: return parse_object(tok);
			case json::TokenType::LBracket: return parse_array(tok);
			case json::TokenType::String: return parse_string(tok);
			case json::TokenType::Number: return parse_number(tok);
			case json::TokenType::Boolean: return parse_boolean(tok);
			case json::TokenType::Null: return parse_null(tok);
			default: throw std::runtime_error("Unexpected token in parse_value");
			}
		}
	}

	json::Value parse_null(Iterator& tok) {
		consume(json::TokenType::Null, tok);
		return json::Value();
	}

	json::Value parse_boolean(Iterator& tok) {
		bool value = (tok->text_value == "true");
		consume(json::TokenType::Boolean, tok);
		return json::Value(value);
	}
	json::Value parse_number(Iterator& tok) {
		try {
			double value = std::stod(tok->text_value);
			consume(json::TokenType::Number, tok);
			return json::Value(value);
		}
		catch (...) {
			throw std::runtime_error("invalid number formatr");
		}
	}
	json::Value parse_string(Iterator& tok) {
		std::string value = tok->text_value;
		consume(json::TokenType::String, tok);
		return json::Value(value);
	}
	json::Value parse_object(Iterator& tok) {
		consume(json::TokenType::LBrace, tok);
		json::Object obj;

		while (tok->type != json::TokenType::RBrace)
		{
			if (tok->type != json::TokenType::String) {
				std::cout << tok->text_value << '\n';
				throw std::runtime_error("the object key should be a string");
			}

			std::string key = tok->text_value;

			consume(json::TokenType::String, tok);
			consume(json::TokenType::Colon, tok);

			json::Value value = parse_value(tok);

			obj[key] = value; // map<string, Value>

			if (tok->type == json::TokenType::Comma) {
				consume(json::TokenType::Comma, tok);
			}
			else if (tok->type != json::TokenType::RBrace) {
				throw std::runtime_error("Expected either Right Brace, either comma");
			}

		}
		consume(json::TokenType::RBrace, tok);
		return json::Value(obj);
	}
	json::Value parse_array(Iterator& tok) {
		consume(json::TokenType::LBracket, tok);

		json::Array arr; //array of "Value"s
		while (tok->type != json::TokenType::RBracket)
		{
			json::Value value = parse_value(tok);
			arr.push_back(value);

			if (tok->type == json::TokenType::Comma) {
				consume(json::TokenType::Comma, tok);
			}
			else if (tok->type != json::TokenType::RBracket) {
				throw std::runtime_error("Expected either Right Bracket, either comma");
			}
		}

		consume(json::TokenType::RBracket, tok);
		return json::Value(arr);
	}
	
};
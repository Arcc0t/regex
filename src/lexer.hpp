#ifndef LEXER_HPP_GUARD
#define LEXER_HPP_GUARD

#include <string>
#include <cstddef>
#include <cstring>
#include <vector>

namespace implementation{
	static const char* op_symbols = "*|()[]";
}

enum class token_type: char {
	symbol, op, any	
}; 

struct token{
	token_type type;
	char value = 0;

	template <typename T>
	void dump(T& stream)
	{
		switch (type){
			case token_type::symbol:
				stream << "SYM<" << value << ">";
				return;
			case token_type::op:
				stream << "OP<" << value << ">";
				return;
			case token_type::any:
				stream << "ANY";
				return;
		}
	}
};

inline
bool operator== (const token& t1, const token& t2)
{
	if (t1.type == token_type::any)
		return t2.type == token_type::any;

	return t1.type == t2.type && t1.value == t2.value; 
}

inline
bool operator!= (const token& t1, const token& t2){
	return !(t1 == t2);
}

class token_stream{
private:
	std::vector<token> data;
	size_t position;


	static bool is_op(char ch) 
	{
		return std::strchr(implementation::op_symbols, ch) != nullptr;
	}

	static bool is_special(char ch)
	{
		return ch == '.' || is_op(ch) || ch == '\\';
	}


public:
	template <typename It>
	bool tokenize(It iter, It end)
	{
		data.clear();
		position = 0;
		for (; iter != end; ++iter){
			
			if (is_op(*iter)){ //processing operator symbols 
				data.push_back(token{token_type::op, *iter});
				continue;
			}
			
			if (*iter == '.'){ //processing . that represents any symbol
				data.push_back(token{token_type::any, *iter});
				continue;
			}
			
			if (*iter == '\\'){ //escape characters
				++iter; //looking at next symbol
					
				if (iter == end || !is_special(*iter)){ //incorrect escape sequance
					data.clear();
					return false;
				}
			}

			data.push_back(token{token_type::symbol, *iter});
			
		}
		return true;
	}
	
	bool tokenize(const std::string& str)
	{
		return tokenize(str.begin(), str.end());
	}

	size_t size() const
	{
		return data.size();
	}

	bool eof() const
	{
		return position == data.size();
	}

	token peek() const
	{
		return data[position];
	}

	token get_token()
	{
		return data[position++];
	}
	
	token_stream& operator >>(token& t)
	{
		t = get_token();
		return *this;
	}	

	void put_back() //probably will never be used
	{
		position--;
	}

	bool get_and_match(token t)
	{
		return t == get_token();
	}

	size_t tokens_left() const
	{
		return data.size() - position;
	}


};

#endif

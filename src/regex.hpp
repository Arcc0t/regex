#ifndef REGEX_HPP_GUARD
#define REGEX_HPP_GUARD
	
#include <cassert>
#include "nfa.hpp"
#include <string>

class regex{
private:
	nfa automata;
public:

	enum class err {
		success, lexical, syntax
	};	

	static 
	const char* err_to_str(err e){
		switch(e){
			case err::lexical:
				return "lexical error";
			case err::syntax:
				return "syntax error";
			default:
				return "success";
		}
	}

	err compile(const std::string& expr);

	bool match(const std::string& str) const
	{
		assert (!automata.is_empty());
		return automata.match(str.cbegin(), str.cend());
	}	
};

#endif

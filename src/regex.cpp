#include "regex.hpp"
#include "regex_compiler.hpp"
#include "parser.hpp"
#include "lexer.hpp"

regex::err regex::compile(const std::string& expr)
{
	token_stream lexer;
	if (!lexer.tokenize(expr.begin(), expr.end()))
		return regex::err::lexical;

	ast parser;
	if (!parser.parse(lexer))
		return regex::err::syntax;

	compiler comp;
	comp.compile(parser.root());
	automata = comp.move_nfa();
	return regex::err::success;
}

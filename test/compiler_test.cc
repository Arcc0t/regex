#include <regex_compiler.hpp>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <iomanip>
int main(int, char **argv){
	token_stream lexer;
	if (!lexer.tokenize("a*"))
		throw std::runtime_error("lexer error");
	ast parser;
	if (!parser.parse(lexer))
		throw std::runtime_error("parser error");

	compiler comp;
	comp.compile(parser.root());
	auto automata = comp.move_nfa();
	std::string s(300000, 'a');
	std::cout << std::boolalpha << automata.match(s.begin(), s.end()) << std::endl;
}

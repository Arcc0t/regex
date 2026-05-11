#include <parser.hpp>
#include <lexer.hpp>
#include <iostream>
#include <iomanip>
int main(int argc, char **argv)
{
	token_stream lexer;
	lexer.tokenize(argv[1]);
	ast parser;
	auto res = parser.parse(lexer);
	std::cout << std::boolalpha << res << std::endl;
}

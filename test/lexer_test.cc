#include <lexer.hpp>
#include <iostream>

int main(int, char **argv)
{
	token_stream s;
	s.tokenize(argv[1]);
	while (!s.eof()){
		auto t = s.get_token();
		t.dump(std::cout);
		std::cout << ' ';
	}	
	std::cout << '\n';
}

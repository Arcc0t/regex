#include <lexer.hpp>
#include <iostream>

int main(void)
{
	token_stream s;
	s.tokenize("(a|b)*.c");
	while (!s.eof()){
		auto t = s.get_token();
		t.dump(std::cout);
		std::cout << ' ';
	}	
	std::cout << '\n';
}

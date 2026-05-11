#include <lexer.hpp>
#include <parser.hpp>
#include <sstream>
#include <iostream>

template <typename Out>
void serialize(Out& out, ast::iterator it)
{
	if (it.is_null()) 
		return; 
	
	if (it.type() != node_type::sym_any && it.type() != node_type::sym_regular)	
		out << '(';	
	serialize(out, it.left());
	switch(it.type()){
		case node_type::sym_any:
			out << '.';
			break;
		case node_type::range:
			out << '[' << it.range_left() << '-' << it.range_right() << ']';
			break;
		case node_type::op_union:
			out << '|';
			break;
		case node_type::op_closure:
			out << '*';
			break;
		case node_type::sym_regular:
			out << it.value();
	}

	serialize(out, it.right());
	if (it.type() != node_type::sym_any && it.type() != node_type::sym_regular)	
		out << ')';	
}

int main()
{
	token_stream lexer;
	lexer.tokenize("(a|b)*c");
	ast parser;
	parser.parse(lexer);
	serialize(std::cout, parser.root());
	std::cout << std::endl;
}

#ifndef PARSER_HPP_GUARD
#define PARSER_HPP_GUARD

#include "lexer.hpp"
#include <deque>

//GRAMMAR:
//	expr ::= cat expr_rest
//	expr_rest ::= | cat expr_rest OR empty
//	cat ::= closure cat
//	closure ::= atom OR atom*
//	atom ::= (expr) OR id OR range
//	range ::= [id-id]

//	*note that | is a terminal symbol there


enum class node_type : char
{
	op_union, op_cat, op_closure, 
	sym_regular, sym_any, range
};

class ast_node{
private:
	char chr1, chr2; //something similar with C unions
public:
	node_type type;
	ast_node* left;
	ast_node* right;

	char& value() {return chr1;} //only to be used with sym_regular
	char& range_left()  {return chr1;} // range_left() and range_right() are only
	char& range_right() {return chr2;} // to be used with node_type::range
	
	ast_node(node_type type, char chr1 = '\0', char chr2 = '\0') : 
		type(type), chr1(chr1), chr2(chr2), left(nullptr), right(nullptr) {}

};

class ast{

public:
	class iterator{
	private:
		ast_node* raw;
	public:
		bool is_null() const
		{
			return raw == nullptr;
		}

		operator bool() const
		{
			return !is_null();
		}

		iterator(ast_node* raw = nullptr) : raw(raw){}

		iterator left() const
		{
			return iterator(raw->left);
		}

		iterator right() const
		{
			return iterator(raw->right);
		}

		node_type type() const
		{
			return raw->type;
		}

		char value() const
		{
			return raw->value();
		}

		char range_left() const
		{
			return raw->range_left();
		}

		char range_right() const
		{
			return raw->range_right();
		}

	};

private:
	std::deque<ast_node> nodes; //deque never invalidates pointers
	ast_node* root_ = nullptr;

	//some sort of arena allocation
	ast_node* allocate(node_type type, char chr1 = '\0', char chr2 = '\0');	
	
	//parsing algorithms
	ast_node* parse_expr(token_stream&);
	ast_node* parse_expr_rest(token_stream&);
	ast_node* parse_cat(token_stream&);
	ast_node* parse_closure(token_stream&);
	ast_node* parse_atom(token_stream&);
	ast_node* parse_range(token_stream&);
	ast_node* parse_id(token_stream&);
public:
	
	bool parse(token_stream&);
	

	bool is_good() const
	{
		return !is_empty();
	}
	operator bool() const
	{
		return is_good();
	}	
	
	size_t size() const
	{
		return nodes.size();
	}
	
	bool is_empty() const 
	{
		return nodes.empty();
	}

	iterator root() const
	{
		return iterator(root_);
	}
	
	
};

#endif

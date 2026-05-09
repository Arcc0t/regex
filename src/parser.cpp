#include "parser.hpp"


ast_node* ast::allocate(node_type type, char chr1, char chr2)
{
	nodes.push_back(ast_node(type, chr1, chr2));
	return &(nodes.back());	
}


ast_node* ast::parse_id(token_stream& stream)
{
	if (stream.eof())
		return nullptr;
	token t = stream.get_token();
	if (t.type != token_type::symbol && t.type != token_type::any)
		return nullptr;
	
	ast_node* result;
	if (t.type == token_type::symbol)
		result = allocate(node_type::sym_regular, t.value);
	else
		result = allocate(node_type::sym_any);

	return result;	
}	

ast_node* ast::parse_range(token_stream& stream)
{
	if (stream.tokens_left() < 5)
		return nullptr;

	if (!stream.get_and_match(token{token_type::op, '['}))
		return nullptr;

	token token_left = stream.get_token();
	
	if (token_left.type != token_type::symbol)
		return nullptr;
	
	if (!stream.get_and_match(token{token_type::symbol, '-'}))
		return nullptr;

	token token_right = stream.get_token();
	
	if (token_right.type != token_type::symbol)
		return nullptr;

	if (!stream.get_and_match(token{token_type::op, ']'}))
		return nullptr;

	char range_left = token_left.value;
	char range_right = token_right.value;

	if (range_left > range_right)
		return nullptr;

	ast_node* result = allocate(node_type::range, range_left, range_right);
	
	return result;
}

ast_node* ast::parse_atom(token_stream& stream)
{
	if (stream.eof())
		return nullptr;

	if (stream.peek() == token{token_type::op, '('}){
		stream.get_token();
		ast_node* result = parse_expr(stream);
		
		if (!result)
			return nullptr;
		if (stream.eof())
			return nullptr;
		if (!stream.get_and_match(token{token_type::op, ')'}))
			return nullptr;

		return result;
	}

	if (stream.peek() == token{token_type::op, '['}){
		ast_node* result = parse_range(stream);
		return result;
	}

	if (stream.peek().type == token_type::op)
		return nullptr;

	return parse_id(stream);
}

ast_node* ast::parse_closure(token_stream& stream)
{
	ast_node* result = parse_atom(stream);
	if (!result)
		return nullptr;
	while (!stream.eof() && stream.peek() == token{token_type::op, '*'}){
		stream.get_token();
		ast_node* tmp = allocate(node_type::op_closure);
		tmp->left = result;
		result = tmp;		
	}
	return result;	
}


ast_node* ast::parse_cat(token_stream& stream)
{
	ast_node* result = parse_closure(stream);
	if (!result)
		return nullptr;

	if (stream.eof())
		return result;

	if	(
		stream.peek() == token{token_type::op, '('} ||
		stream.peek() == token{token_type::op, '['} ||
		stream.peek().type == token_type::symbol    ||
		stream.peek().type == token_type::any	
		){
		ast_node* right = parse_cat(stream);
		if (!right)
			return nullptr;
		ast_node* temp = allocate(node_type::op_cat);
		temp->left = result;
		temp->right = right;
		result = temp;
	}

	return result;
}

ast_node* ast::parse_expr_rest(token_stream& stream)
{
	if (stream.eof())
		return nullptr;

	if (!stream.get_and_match(token{token_type::op, '|'}))
		return nullptr;

	ast_node* result = allocate(node_type::op_union);

	ast_node* right = parse_cat(stream);
	
	if (!right)
		return nullptr;
	
	if (!stream.eof() && stream.peek() == token{token_type::op, '|'}){
		ast_node* tmp = parse_expr_rest(stream);
		if (!tmp)
			return nullptr;
		tmp->left = right;
		right = tmp;
	}

	result->right = right;
	return result;
}

ast_node* ast::parse_expr(token_stream& stream)
{
	ast_node* left = parse_cat(stream);
	if (!left)
		return nullptr;

	ast_node* result;

	if (!stream.eof() && stream.peek() == token{token_type::op, '|'}){
		result = parse_expr_rest(stream);
		if (!result)
			return nullptr;
		result->left = left;
	} else {
		result = left;
	}

	return result;
}

bool ast::parse(token_stream& stream)
{
	root_ = parse_expr(stream);
	if (root_ && stream.eof())
		return true;
	nodes.clear();
	root_ = nullptr;
	return false;
	
}

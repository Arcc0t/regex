#ifndef REGEX_COMPILER_HPP_GUARD
#define REGEX_COMPILER_HPP_GUARD

#include "nfa.hpp"
#include "parser.hpp"
#include <utility>
#include <cassert>


class compiler{
private:
	nfa automata;
	
	auto compile_node(ast::iterator node)
		-> std::pair<nfa::state_t, nfa::state_t>
	{
		assert(!node.is_null());
		switch(node.type()){
			case node_type::op_union:
			       return compile_union(node);
			case node_type::op_cat:
			       return compile_cat(node);
			case node_type::op_closure:
			       return compile_closure(node);
			case node_type::sym_regular:
			case node_type::sym_any:
			       return compile_symbol(node);
			case node_type::range:
			       return compile_range(node);
		}
		assert(false);
		return std::make_pair(-1, -1);
	}

	auto compile_union(ast::iterator node)
		-> std::pair<nfa::state_t, nfa::state_t>
	{
		assert(node.type() == node_type::op_union);

		auto left = compile_node(node.left());
		auto right = compile_node(node.right());

		auto q0 = automata.add_state();
		auto qf = automata.add_state();
		
		automata.add_transition(q0, nfa::empty, left.first);
		automata.add_transition(q0, nfa::empty, right.first);

		automata.add_transition(left.second, nfa::empty, qf);
		automata.add_transition(right.second, nfa::empty, qf);

		return std::make_pair(q0, qf);

	}
	
	auto compile_cat(ast::iterator node)
		-> std::pair<nfa::state_t, nfa::state_t>
	{
		assert(node.type() == node_type::op_cat);

		auto left = compile_node(node.left());
		auto right = compile_node(node.right());

		automata.add_transition(left.second, nfa::empty, right.first);

		return std::make_pair(left.first, right.second);
	}
	
	auto compile_closure(ast::iterator node)
		-> std::pair<nfa::state_t, nfa::state_t>
	{
		assert(node.type() == node_type::op_closure);
		
		assert(node.right().is_null());

		auto left = compile_node(node.left());

		auto q = automata.add_state();
		automata.add_transition(q, nfa::empty, left.first);
		automata.add_transition(left.second, nfa::empty, q);

		return std::make_pair(q, q);
	}
	
	auto compile_symbol(ast::iterator node)
		-> std::pair<nfa::state_t, nfa::state_t>
	{
		assert(node.type() == node_type::sym_any
			|| node.type() == node_type::sym_regular);

		assert(node.left().is_null());
		assert(node.right().is_null());

		auto q0 = automata.add_state();
		auto qf = automata.add_state();

		char sym = node.type() == node_type::sym_any? nfa::any: node.value();
		
		automata.add_transition(q0, sym, qf);

		return std::make_pair(q0, qf);

	}
	
	auto compile_range(ast::iterator node)
		-> std::pair<nfa::state_t, nfa::state_t>
	{
		assert(node.type() == node_type::range);
		assert(node.left().is_null());
		assert(node.right().is_null());

		auto q0 = automata.add_state();
		auto qf = automata.add_state();

		for (char ch = node.range_left(); ch <= node.range_right(); ++ch)
			automata.add_transition(q0, ch, qf);
		
		return std::make_pair(q0, qf);
	}

public:
	void compile(ast::iterator root)
	{
		auto result = compile_node(root);
		automata.set_starting(result.first);
		automata.set_final(result.second);
	}

	nfa&& move_nfa()
	{
		return std::move(automata);
	}

	const nfa& get_nfa()
	{
		return automata;
	}
};	

#endif

#ifndef NFA_HPP_GUARD
#define NFA_HPP_GUARD

#include <vector>
#include <cstddef>
#include "hash_map.hpp"
#include <climits>

struct hash_char{
	size_t operator() (char ch) const
	{
		static_assert(CHAR_BIT == 8);
		unsigned char ch_ = ch;
		return (ch_ >> 4) + ((ch_ & 0xf) << 4);
	}
};


// ===== NFA CLASS ===== 


class nfa {
public:
//====== SYMBOLIC CONSTANTS ======

	static constexpr char empty	=  0;
	static constexpr char any	= -1;

//====== AUTOMATA PUBLIC TYPENAMES ======
	
	using state_t = int;
	using state_set = std::vector<state_t>;

private:

//===== AUTOMATA PRIVATE TYPENAMES ======
	
	using transition_func_t =
		std::vector<hash_map<char, 
				state_set, 
				hash_char
				>>;
public:
	
	class efficient_set {
		state_set data;
		std::vector<bool> in_set;
	public:
		bool contains(state_t state) const
		{
			return in_set[state];
		}

		bool insert(state_t state)
		{
			if (in_set[state])
				return false;
			in_set[state] = true;
			data.push_back(state);
			return true;
		}
		
		void clear()
		{
			data.clear();
			for (size_t i = 0; i < in_set.size(); ++i)
				in_set[i] = false;
		}

		bool empty() const { return data.empty(); }

		auto begin() { return data.begin(); }

		auto end() { return data.end(); }

		auto cbegin() const {return data.cbegin();}

		auto cend() const {return data.cend();}

		efficient_set(int states) : in_set(states, false)
		{
			data.reserve(states);
		}

		void swap_and_clear(state_set& other)
		{
			data.swap(other);
			clear();
		}
	};

private:	

//===== FIELDS ======
	
	int states_count;
	transition_func_t delta;
	state_set dummy_empty_set; //to be returned from transition
				   //when the set is empty
	state_t q0; //starting state
	state_t qf; //final state

//===== PRIVATE METHODS ======

	void epsilon_closure (const state_set& input, efficient_set& output) const;

	void move (char ch, const nfa::state_set& input, nfa::efficient_set& output) const;
	
	void epsilon_closure_of_move(
		char ch,
		state_set& input,
		efficient_set& output) const;	



public:

//====== PUBLIC METHODS ======
	
	state_t add_state();

	bool add_transition(state_t q1, char ch, state_t q2);

	const state_set& transition(state_t q, char ch) const;

	void set_final(state_t q) {qf = q;}

	void set_starting(state_t q) {q0 = q;}

	template <typename It>
	bool match (It begin, It end) const
	{	

		state_set input = {q0};
		input.reserve(states_count);
		efficient_set output(states_count);
		
		epsilon_closure(input, output);
		
		for (auto it = begin; it != end; ++it){
			output.swap_and_clear(input);
			epsilon_closure_of_move(*it, input, output);
		}

		return output.contains(qf);



	}

	bool is_empty() const {return states_count == 0;}

	// ===== CONSTRUCTOR ======

	nfa() : states_count(0){}

	
};

#endif

#include "nfa.hpp"

nfa::state_t nfa::add_state()
{
	state_t res = states_count++;
	delta.resize(states_count);
	return res;

}

bool nfa::add_transition(state_t q1, char ch, state_t q2)
{
	if (q1 >= states_count || q2 >= states_count)
		return false;
	delta[q1][ch].push_back(q2);
	return true;
}

const nfa::state_set& nfa::transition(state_t q, char ch) const
{
	auto ptr = delta[q].find(ch);	
	if (ptr)
		return *ptr;
	return dummy_empty_set;
}

void 
nfa::epsilon_closure(const nfa::state_set& input, nfa::efficient_set& output)
	const
{
	for (auto s: input){
		if (output.contains(s))
			continue;
		output.insert(s);
		epsilon_closure(transition(s, nfa::empty), output);
	}
}

void nfa::move(
		char ch,
		const nfa::state_set& input,
		nfa::efficient_set& output
	      ) const
{
	for (auto q: input){
		const auto& Set = transition(q, ch);
	       	for (auto s: Set)
			output.insert(s);

		const auto& SetAny = transition(q, nfa::any);
		for (auto s: SetAny)
			output.insert(s);
	}
}

void nfa::epsilon_closure_of_move(
		char ch,
		state_set& input,
		nfa::efficient_set& output) const
{
	move(ch, input, output);
	output.swap_and_clear(input);
	epsilon_closure(input, output);
}



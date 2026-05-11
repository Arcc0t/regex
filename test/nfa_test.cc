#include <nfa.hpp>
#include <iostream>
#include <iomanip>
#include <string>

int main(int, char **argv)
{
	nfa automata;
	auto q1 = automata.add_state();
	auto q2 = automata.add_state();
	auto q3 = automata.add_state();
	
	automata.add_transition(q1, 'a', q2);
	automata.add_transition(q2, 'b', q3);
	automata.set_starting(q1);
	automata.set_final(q3);
	std::string s = argv[1];
	std::cout << std::boolalpha << automata.match(s.begin(), s.end()) << std::endl;	
}

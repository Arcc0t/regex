#include <hash_map.hpp>
#include <cassert>
#include <iostream>
#include <vector>

template <typename Cont>
void dump(const Cont& cont){
	std::cout << '{';
	for (auto& v: cont)
		std::cout << v << ' ';
	std::cout << '}';
}

int main()
{
	using state_set = std::vector<int>;
	hash_map<char, state_set> map;
	//map['a'].push_back(42);
	dump(map['a']);
}

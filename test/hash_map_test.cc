#include "hash_map.hpp"
#include <cstdio>
#include <iostream>
#include <iostream>
#include <cassert>
#include <ctime>
#include <cstdlib>
#include <utility>
int f(int n){
	return (137 * n + 11) %  65537;
}

int main()
{
	std::srand(std::time(nullptr));
	hash_map<int, int> m(137);
#if 1 
	m.max_load_factor(0.5);
#endif
	std::vector<int> args(10000);
	for (auto& arg: args)
		arg = std::rand() % 65537;
	
	for (auto arg: args)
		m.insert(arg, f(arg));
	auto map = (m);
	for (auto arg: args)
		assert(*map.find(arg) == f(arg));

	std::printf("size = %ld, buckets = %ld\n", (long) map.size(), (long) map.buckets());	
}


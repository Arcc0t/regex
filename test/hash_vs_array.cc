#include <unordered_map>
#include <cstring>
#include <cstdlib>
#include <math.h>
#include <vector>
#include <cassert>
#include "hash_map.hpp"
#include <utility>

#ifndef SIZE
#define SIZE 128 
#endif

void bench_linear(int count)
{
	std::vector<std::pair<char, float>> table(SIZE);
	for (int i = 0; i < SIZE; ++i)
		table[i] = std::pair<char, float>(i, sinf(i));

	for (int i = 0; i < count; ++i){
		int val = rand() % SIZE;
		for (auto p: table)
			if (p.first == val)
				break;
	}
}
void bench_hash(int count)
{
	std::unordered_map<char, float> ht;

	for (int i = 0; i < SIZE; ++i)
		ht.insert({i, sinf(i)});

	
	for (int i = 0; i < count; ++i)
	       auto it = ht.find(rand() % SIZE);	

}

void bench_custom_hash(int count)
{
	hash_map<char, float> ht(120);

	for (int i = 0; i < SIZE; ++i)
		ht.insert(i, sinf(i));

	
	for (int i = 0; i < count; ++i)
	       auto it = ht.find(rand() % SIZE);	

}

void bench_array(int count)
{
	float ht[SIZE];
	for (int i = 0; i < SIZE; ++i)
		ht[i] = sinf(i);
	
	for (int i = 0; i < count; ++i)
		auto it = ht[rand() % SIZE];
}

void bench_vector(int count)
{
	std::vector<float> ht(SIZE);
	for (int i = 0; i < SIZE; ++i)
		ht[i] = sinf(i);
	
	for (int i = 0; i < count; ++i)
		auto it = ht[rand() % SIZE];

}

int main(int argc, char** argv)
{
	int count = 1000;
	if (argc == 3)
		count = atoi(argv[2]);
	
	if (std::strcmp(argv[1], "hash") == 0)
		for (int i = 0; i < count; ++i)
			bench_hash(count);

	else if (std::strcmp(argv[1], "array") == 0)
		for (int i = 0; i < count; ++i)
			bench_array(count);

	else if (std::strcmp(argv[1], "vector") == 0)
		for (int i = 0; i < count; ++i)
			bench_vector(count);
	
	else if (std::strcmp(argv[1], "custom") == 0)
		for (int i = 0; i < count; ++i)
			bench_custom_hash(count);

	else if (std::strcmp(argv[1], "linear") == 0)
		for (int i = 0; i < count; ++i)
			bench_linear(count);
	
	else
		return 80085;
}

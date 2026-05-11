#include <map>
#include <cstdlib>
#include <unordered_map>

#ifndef COUNT
#define COUNT 1000000
#endif

int main(){
#ifdef HASH
	std::unordered_map<int, int> data;
#else
	std::map<int, int> data;
#endif
	for (int i = 0; i < 100; ++i){
		data.insert({rand() % 1000, 0});
	} 
	
	for (int i = 0; i < COUNT; ++i){
		auto it = data.find(rand() % 1000);
	}

}

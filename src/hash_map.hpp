#ifndef HASH_MAP_HPP_GUARD
#define HASH_MAP_HPP_GUARD

#include <cstddef>
#include <utility>
#include <vector>




template<typename K, typename T, typename Hash = std::hash<K>>
class hash_map{
private:

// ===== LINKED LIST NODE STRUCT ======

	struct node{
		K key;
		T value;
		int next;
		node (const K& key, const T& value, int next = -1) : 
			key(key), value(value), next(next){}
	};
// ===== FIELDS =====
	std::vector<node> pool;
	std::vector<int> table;
	Hash h;
	double max_load_ = 0.75;

// ===== PRIVATE METHODS =======

	void insert_node(int pool_index)
	{
		if (table.empty())
			table.resize(2, -1);

		auto hash = (h(pool[pool_index].key) & (table.size() - 1));
		if (table[hash] != -1)
			pool[pool_index].next = table[hash];
		table[hash] = pool_index;
	}
	
	static
	size_t pow_of_2_ceil(size_t n)
	{
		size_t res = 1;
		while (res < n)
			res <<= 1;
		return res;
	}


	T* find_impl(const K& key) const
	{
		if (empty())
			return nullptr;
		auto hash = (h(key) & (table.size() - 1));
		for (auto it = table[hash]; it != -1; it = pool[it].next)
			if (pool[it].key == key)
				return &const_cast<T&>(pool[it].value);
		
		return nullptr;
	}

public:

// ====== CONSTRUCTOR =======

	hash_map(size_t buckets, Hash h = Hash{}):
		table(pow_of_2_ceil(buckets), -1), h(h)
	{
		pool.reserve(buckets);
	}

	hash_map(Hash h = Hash{}) : h(h){}

// ====== PUBLIC METHODS ======

	//sets the number of buckets to the lowest power of 2
	//higher than the argument and reinserts all the nodes
	void rehash(size_t buckets)
	{
		buckets = pow_of_2_ceil(buckets);
		table.resize(buckets);
		for (auto& index: table)
			index = -1;
		for (int i = 0; i < pool.size(); ++i){
			insert_node(i);
		}
	}

	// inserts node and does rehash if load factor got greater
	// then the maximum load factor. returns a referense
	// to inserted value	

	T& insert(const K& key, const T& val)
	{
		pool.emplace_back(key, val, -1);
		insert_node(pool.size() - 1);
		while (load_factor() > max_load_factor())
			rehash(pool.size() << 1);
		return pool.back().value;
	}

	// finds an element by key, if there is no such element,
	// creates one with default value. Returns reference

	T& operator[](const K& key)
	{
		auto ptr = find(key);
		if (ptr)
			return *ptr;
		insert(key, T());
		return pool.back().value;

	}

	//finds an element in const referred map
	//and returns constant pointer to the value
	//or nullptr if there is no element with such key

	const T* find(const K& key) const
	{
		return find_impl(key);
	}

	//non-const version of find, returns non-const pointer

	T* find(const K& key) 
	{
		return find_impl(key);
	}

	size_t buckets() const
	{
		return table.size();
	}

	size_t size() const 
	{
		return pool.size();
	}

	double load_factor() const
	{
		return 1.0 * size() / buckets();
	}

	double max_load_factor() const
	{
		return max_load_;	
	}

	void max_load_factor(double val)
	{
		max_load_ = val;
	}

	bool empty() const
	{
		return size() == 0;
	}


};

#endif

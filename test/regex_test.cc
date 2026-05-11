#include <regex.hpp>
#include <iostream>

int main(int, char** argv)
{
	regex matcher;
	auto err = matcher.compile(argv[1]);
	if (err != regex::err::success){
		std::cerr << regex::err_to_str(err) << std::endl;
		return 1;
	}

	std::cout << std::boolalpha << matcher.match(argv[2]) << std::endl;
}

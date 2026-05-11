cmake_minimum_required(VERSION 3.0)

project(RegexLib)

add_library(regex)

target_include_directories(regex
	PUBLIC include
	PRIVATE src
	)

target_sources(regex PRIVATE 
	src/regex.cpp
	src/parser.cpp
	src/nfa.cpp
	)


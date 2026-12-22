CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined

.PHONY: test clean

test: build/test_book
	./build/test_book

build/test_book: model/book.cpp model/test_book.cpp model/book.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) model/book.cpp model/test_book.cpp -o $@

clean:
	rm -rf build

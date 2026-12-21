GTEST_PREFIX := $(shell brew --prefix googletest)
myapp: inventory_main.o inventory.o
	clang inventory_main.o inventory.o -o myapp

inventory_main.o: inventory_main.c inventory.h
	clang -c inventory_main.c -o inventory_main.o

inventory.o: inventory.c inventory.h
	clang -c inventory.c -o inventory.o

test: inventory.o
	clang++ -std=c++17 -I$(GTEST_PREFIX)/include inventory_test.cpp inventory.o -L$(GTEST_PREFIX)/lib -lgtest -lgtest_main -pthread -o test_runner
	./test_runner

clean:
	rm -f myapp inventory_main.o inventory.o test_runner

.PHONY: clean test
#include <iostream>
#include "CustomAllocator.h"

int main() {
	Allocator<int> mem;
	int* a = mem.allocate(5);
	mem.construct(a, 6);
	std::cout << *a;
	mem.deallocate(a, sizeof(a));
	return 0;
}
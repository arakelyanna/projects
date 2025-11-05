#include <iostream>
#include "MemoryPool.h"

class Point {
	int x = 0;
	int y = 0;
public:
	Point(int a, int b) :x(a), y(b) {
		std::cout << x <<' ' << y << " constructor\n";
	}
	~Point() {
		std::cout << x << ' ' << y << " destructor\n";
	}
};

int main() {

	MemoryPool<Point> pool(10);
	Point* A = pool.newElement(5, 8);
	Point* B = pool.newElement(0, -1);
	pool.deleteElement(A);
	return 0;
}
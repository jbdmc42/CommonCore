#include "Fixed.hpp"

int main( void ) {
    Fixed x(6);
	Fixed y(2);

	std::cout << "\n=== Comparison Operators ===" << std::endl;
	std::cout << std::boolalpha;
	std::cout << "x > y:  " << (x > y) << std::endl;
	std::cout << "x < y:  " << (x < y) << std::endl;
	std::cout << "x >= y: " << (x >= y) << std::endl;
	std::cout << "x <= y: " << (x <= y) << std::endl;
	std::cout << "x == y: " << (x == y) << std::endl;
	std::cout << "x != y: " << (x != y) << std::endl;

	std::cout << "\n=== Arithmetic Operators ===" << std::endl;
	std::cout << "x + y: " << (x + y) << std::endl;
	std::cout << "x - y: " << (x - y) << std::endl;
	std::cout << "x * y: " << (x * y) << std::endl;
	std::cout << "x / y: " << (x / y) << std::endl;

	std::cout << "\n=== Decrement Operators ===" << std::endl;
	std::cout << "Before: " << x << std::endl;
	std::cout << "Pre-decrement: " << --x << std::endl;
	std::cout << "Post-decrement: " << x-- << std::endl;
	std::cout << "After: " << x << std::endl;

	std::cout << "\n=== Non-const Min / Max ===" << std::endl;
	std::cout << "Min: " << Fixed::min(x, y) << std::endl;
	std::cout << "Max: " << Fixed::max(x, y) << std::endl;

	const Fixed c1(10);
	const Fixed c2(20);

	std::cout << "\n=== Const Min / Max ===" << std::endl;
	std::cout << "Min: " << Fixed::min(c1, c2) << std::endl;
	std::cout << "Max: " << Fixed::max(c1, c2) << std::endl;
}
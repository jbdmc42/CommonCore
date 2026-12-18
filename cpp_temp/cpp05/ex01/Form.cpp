#include "Form.hpp"

Form::Form( void )
{
	std::cout << CYAN << " >>> Default constructor called <<< " << RESET << std::endl;
}

Form::Form( const Form &other )
{
	*this = other;
	std::cout << CYAN << " >>> Copy constructor called <<< " << RESET << std::endl;
}

Form &Form::operator=( const Form &other )
{
	if (this != &other) {
		// Copy your attributes here
	}
	return *this;
}

Form::~Form( void )
{
	std::cout << RED << "\n >>> Destructor called <<< " << RESET << std::endl;
}


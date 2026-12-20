#include "ShrubberyCreationForm.hpp"

ShrubberyCreationForm::ShrubberyCreationForm( void )
{
	std::cout << CYAN << " >>> ShrubberyCreationForm constructor called <<< " << RESET << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm( const ShrubberyCreationForm &other )
{
	*this = other;
	std::cout << CYAN << " >>> ShrubberyCreationForm copy constructor called <<< " << RESET << std::endl;
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=( const ShrubberyCreationForm &other )
{
	if (this != &other) {
		// Copy your attributes here
	}
	return (*this);
}

ShrubberyCreationForm::~ShrubberyCreationForm( void )
{
	std::cout << RED << "\n >>> ShrubberyCreationForm destructor called <<< " << RESET << std::endl;
}


// Setters


// Getters


// Member Functions / Methods


// Exceptions


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const ShrubberyCreationForm &shrubberycreationform)
{
	// Call getters to 'out' with '<<'
	return (out);
}

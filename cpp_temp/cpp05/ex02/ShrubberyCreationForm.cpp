#include "ShrubberyCreationForm.hpp"

ShrubberyCreationForm::ShrubberyCreationForm( const std::string &target )
	: AForm("Shrubbery Creation", false, 145, 137), _target(target)
{
	std::cout << CYAN << " >>> Shrubbery Creation Form constructor called <<< " << RESET << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm( const ShrubberyCreationForm &other )
{
	*this = other;
	std::cout << CYAN << " >>> Shrubbery Creation Form copy constructor called <<< " << RESET << std::endl;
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
	std::cout << RED << "\n >>> Shrubbery Creation Form destructor called <<< " << RESET << std::endl;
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

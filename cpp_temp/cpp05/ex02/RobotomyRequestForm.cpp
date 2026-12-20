#include "RobotomyRequestForm.hpp"

RobotomyRequestForm::RobotomyRequestForm( void )
{
	std::cout << CYAN << " >>> RobotomyRequestForm constructor called <<< " << RESET << std::endl;
}

RobotomyRequestForm::RobotomyRequestForm( const RobotomyRequestForm &other )
{
	*this = other;
	std::cout << CYAN << " >>> RobotomyRequestForm copy constructor called <<< " << RESET << std::endl;
}

RobotomyRequestForm &RobotomyRequestForm::operator=( const RobotomyRequestForm &other )
{
	if (this != &other) {
		// Copy your attributes here
	}
	return (*this);
}

RobotomyRequestForm::~RobotomyRequestForm( void )
{
	std::cout << RED << "\n >>> RobotomyRequestForm destructor called <<< " << RESET << std::endl;
}


// Setters


// Getters


// Member Functions / Methods


// Exceptions


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const RobotomyRequestForm &robotomyrequestform)
{
	// Call getters to 'out' with '<<'
	return (out);
}

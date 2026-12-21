#include "RobotomyRequestForm.hpp"

RobotomyRequestForm::RobotomyRequestForm( void )
{
	std::cout << CYAN << " >>> Robotomy Request Form constructor called <<< " << RESET << std::endl;
}

RobotomyRequestForm::RobotomyRequestForm( const RobotomyRequestForm &other )
{
	*this = other;
	std::cout << CYAN << " >>> Robotomy Request Form copy constructor called <<< " << RESET << std::endl;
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
	std::cout << RED << "\n >>> Robotomy Request Form destructor called <<< " << RESET << std::endl;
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

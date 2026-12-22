#include "PresidentialPardonForm.hpp"

PresidentialPardonForm::PresidentialPardonForm( void )
	: AForm("Presidential Pardon Form", false, 25, 5), _target("None")
{
	std::cout << CYAN << " >>> Default Presidential Pardon Form constructor called <<< " << RESET << std::endl;
}

PresidentialPardonForm::PresidentialPardonForm( const std::string &target )
	: AForm("Presidential Pardon Form", false, 25, 5), _target(target)
{
	std::cout << CYAN << " >>> Presidential Pardon Form constructor called <<< " << RESET << std::endl;
}

PresidentialPardonForm::PresidentialPardonForm( const PresidentialPardonForm &other )
{
	*this = other;
	std::cout << CYAN << " >>> Presidential Pardon Form copy constructor called <<< " << RESET << std::endl;
}

PresidentialPardonForm &PresidentialPardonForm::operator=( const PresidentialPardonForm &other )
{
	if (this != &other) {
		_target = other._target;
	}
	return (*this);
}

PresidentialPardonForm::~PresidentialPardonForm( void )
{
	std::cout << RED << "\n >>> Presidential Pardon Form destructor called <<< " << RESET << std::endl;
}


// Setters


// Getters


// Member Functions / Methods


// Exceptions


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const PresidentialPardonForm &presidentialpardonform)
{
	// Call getters to 'out' with '<<'
	return (out);
}

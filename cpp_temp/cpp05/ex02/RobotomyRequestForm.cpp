#include "RobotomyRequestForm.hpp"

RobotomyRequestForm::RobotomyRequestForm( void )
	: AForm("Robotomy Request Form", false, 72, 45), _target("None")
{
	std::cout << CYAN << " >>> Default Robotomy Request Form constructor called <<< " << RESET << std::endl;
}

RobotomyRequestForm::RobotomyRequestForm( const std::string &target )
	: AForm("Robotomy Request Form", false, 72, 45), _target(target)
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
		_target = other._target;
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
RobotomyRequestForm::FilestreamErrorException::FilestreamErrorException(const std::string &message)
	: _message(message)
{
}

RobotomyRequestForm::FilestreamErrorException::~FilestreamErrorException() throw()
{
}

const char *RobotomyRequestForm::FilestreamErrorException::what() const throw()
{
	return (_message.c_str());
}

// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const RobotomyRequestForm &robotomyrequestform)
{
	// Call getters to 'out' with '<<'
	return (out);
}

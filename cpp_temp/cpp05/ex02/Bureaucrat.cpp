#include "Bureaucrat.hpp"

Bureaucrat::Bureaucrat( void )
	: _name("Bureaucrat"), _grade(75)
{
	std::cout << CYAN << " >>> Bureaucrat default constructor called <<< " << RESET << std::endl;	
}

Bureaucrat::Bureaucrat( const std::string name, int grade )
	: _name(name)
{
	if (grade > 150)
		throw Bureaucrat::GradeTooLowException();
	else if (grade < 1)
		throw Bureaucrat::GradeTooHighException();

	this->_grade = grade;

	std::cout << CYAN << " >>> Bureaucrat constructor called <<< " << RESET << std::endl;
}

Bureaucrat::Bureaucrat( const Bureaucrat &other )
	: _name(other._name), _grade(other._grade)
{
	std::cout << CYAN << " >>> Bureaucrat copy constructor called <<< " << RESET << std::endl;
}

Bureaucrat &Bureaucrat::operator=( const Bureaucrat &other )
{
	if (this != &other) {
		_grade = other._grade;
	}
	return (*this);
}

Bureaucrat::~Bureaucrat( void )
{
	std::cout << RED << " >>> Bureaucrat destructor called <<< " << RESET << std::endl;
}


// Getters
const std::string	Bureaucrat::getName( void ) const
{
	return (this->_name);
}

int		Bureaucrat::getGrade( void ) const
{
	return (this->_grade);
}


// Member Functions / Methods
void	Bureaucrat::incrementGrade( void )
{
	if (this->_grade == 1)
	{
		std::cout << RED << "\n\n !!! Error: could not upgrade bureaucrat " << PURPLE << this->_name << RED << " !!! \n\n" << RESET << std::endl;
		throw Bureaucrat::GradeTooHighException();
	}
	this->_grade -= 1;
	std::cout << "\n" << PURPLE << this->_name << RESET << " was upgraded from grade " << RED << (this->_grade + 1) << RESET << " to " << RED << this->_grade << RESET << std::endl;
}

void	Bureaucrat::decrementGrade( void )
{
	if (this->_grade == 150)
	{
		std::cout << RED << "\n\n !!! Error: could not downgrade bureaucrat " << PURPLE << this->_name << RED << " !!! \n\n" << RESET << std::endl;
		throw Bureaucrat::GradeTooLowException();
	}
	this->_grade += 1;
	std::cout << "\n" << PURPLE << this->_name << RESET << " was downgraded from grade " << RED << (this->_grade - 1) << RESET << " to " << RED << this->_grade << RESET << std::endl;
}

void	Bureaucrat::signForm(Form &form)
{
	form.beSigned(*this);
}


// Exceptions
const char *Bureaucrat::GradeTooHighException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mBureaucrat grade is \033[1;31mtoo high\033[0m.\n\n");
}

const char *Bureaucrat::GradeTooLowException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mBureaucrat grade is \033[1;31mtoo low\033[0m.\n\n");
}


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const Bureaucrat &bureaucrat)
{
	out << BROWNISH << "\n===== Bureaucrat ====="
		<< PURPLE << bureaucrat.getName() 
		<< WHITE << "'s grade is " 
		<< RED << bureaucrat.getGrade() << WHITE << ".\n" << RESET;
	return (out);
}
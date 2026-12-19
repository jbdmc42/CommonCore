#include "Form.hpp"

Form::Form( const std::string name, bool isSigned, const int gradeToSign, const int gradeToExecute )
	: _name(name), _isSigned(isSigned), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute) 
{
	this->checkGrade(gradeToSign);
	this->checkGrade(gradeToExecute);

	std::cout << CYAN << " >>> Form constructor called <<< " << RESET << std::endl;
}

Form::Form( const Form &other )
	: _name(other._name), _isSigned(other._isSigned), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute)
{
	std::cout << CYAN << " >>> Form copy constructor called <<< " << RESET << std::endl;
}

Form &Form::operator=( const Form &other )
{
	if (this != &other) {
		_isSigned = other._isSigned;
	}
	return (*this);
}

Form::~Form( void )
{
	std::cout << RED << "\n >>> Form destructor called <<< " << RESET << std::endl;
}


// Getters
const std::string	Form::getName( void ) const
{
	return (this->_name);
}

bool		Form::getState( void ) const
{
	return (this->_isSigned);
}

const int	Form::getGradeToSign( void ) const
{
	return (this->_gradeToSign);
}

const int	Form::getGradeToExecute( void ) const
{
	return (this->_gradeToExecute);
}


// Member functions / methods
void	Form::beSigned(Bureaucrat &bureaucrat)
{
	this->checkGrade(bureaucrat.getGrade());

	if (bureaucrat.getGrade() <= this->_gradeToSign && !(this->_isSigned))
	{
		this->_isSigned = true;
		std::cout << WHITE << "\n\nBureaucrat " 
				  << RED << bureaucrat.getName()
				  << WHITE << " just signed "
				  << RED << this->_name
				  << WHITE << ".\n\n"
				  << RESET << std::endl;
		return ;
	}
	else if (bureaucrat.getGrade() <= this->_gradeToSign && this->_isSigned)
		throw Form::FormAlreadySigned();
	else if (bureaucrat.getGrade() > this->_gradeToSign)
		throw Form::GradeTooLowException();
}

void	Form::checkGrade(int grade)
{
	if (grade < MAX)
		throw Form::GradeTooHighException();
	else if (grade > MIN)
		throw Form::GradeTooLowException();
}


// Exceptions
const char *Form::GradeTooHighException::what() const throw()
{
	return ("\n\nForm grade is \033[1;31mtoo low\033[0m.\n\n");
}

const char *Form::GradeTooLowException::what() const throw()
{
	return ("\n\nForm grade is \033[1;31mtoo low\033[0m.\n\n");
}

const char *Form::FormAlreadySigned::what() const throw()
{
	return ("\n\nForm is already signed.\n\n");
}


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const Form &form)
{
	out << BROWNISH << "===== Form =====\n"
		<< WHITE << "\nName: " << RED << form.getName()
		<< WHITE << "\nSigned: " << RED << (form.getState() ? "Yes" : "No")
		<< WHITE << "\nGrade to sign: " << RED << form.getGradeToSign()
		<< WHITE << "\nGrade to execute: " << RED << form.getGradeToExecute() << RESET;
	return (out);
}
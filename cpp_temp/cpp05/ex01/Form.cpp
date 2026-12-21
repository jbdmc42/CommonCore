#include "Form.hpp"

Form::Form( void )
	: _name("Form"), _isSigned(false), _gradeToSign(75), _gradeToExecute(75)
{
	std::cout << CYAN << " >>> Form default constructor called <<< " << RESET << std::endl;	
}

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
	std::cout << RED << " >>> Form destructor called <<< " << RESET << std::endl;
}


// Getters
const std::string	Form::getName( void ) const
{
	return (this->_name);
}

bool	Form::getState( void ) const
{
	return (this->_isSigned);
}

int		Form::getGradeToSign( void ) const
{
	return (this->_gradeToSign);
}

int		Form::getGradeToExecute( void ) const
{
	return (this->_gradeToExecute);
}


// Member functions / methods
void	Form::beSigned(Bureaucrat &bureaucrat)
{
	if (bureaucrat.getGrade() <= this->_gradeToSign && !(this->_isSigned))
	{
		this->_isSigned = true;
		std::cout << WHITE << "\n\nBureaucrat " 
				  << PURPLE << bureaucrat.getName()
				  << WHITE << " just signed "
				  << RED << this->_name
				  << WHITE << ".\n\n"
				  << RESET << std::endl;
		return ;
	}
	else if (bureaucrat.getGrade() <= this->_gradeToSign && this->_isSigned)
		throw Form::FormAlreadySignedException();
	else if (bureaucrat.getGrade() > this->_gradeToSign)
		throw GradeTooLowException("\n\n\033[1;33mException: \033[0mBureaucrat grade is \033[1;31mtoo low\033[0m. Cannot sign form.\n");
}

void	Form::checkGrade(int grade)
{
	if (grade < MAX)
		throw Form::GradeTooHighException();
	else if (grade > MIN)
		throw GradeTooLowException("\n\n\033[1;33mException: \033[0mForm grade is \033[1;31mtoo low\033[0m.\n");
}


// Exceptions
const char *Form::GradeTooHighException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mForm grade is \033[1;31mtoo high\033[0m.\n");
}

Form::GradeTooLowException::GradeTooLowException(
    const std::string &message) : _message(message)
{
}

Form::GradeTooLowException::~GradeTooLowException() throw()
{
}

const char *Form::GradeTooLowException::what() const throw()
{
	return (_message.c_str());
}

const char *Form::FormAlreadySignedException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mForm is already signed.\n");
}


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const Form &form)
{
	out << BROWNISH << "===== Form ====="
		<< WHITE << "\nName: " << RED << form.getName()
		<< WHITE << "\nSigned: " << RED << (form.getState() ? "Yes" : "No")
		<< WHITE << "\nGrade to sign: " << RED << form.getGradeToSign()
		<< WHITE << "\nGrade to execute: " << RED << form.getGradeToExecute() << "\n" << RESET;
	return (out);
}
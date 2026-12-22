#include "AForm.hpp"

AForm::AForm( void )
	: _name("Abstract Form"), _isSigned(false), _gradeToSign(75), _gradeToExecute(75)
{
	std::cout << CYAN << " >>> Abstract Form default constructor called <<< " << RESET << std::endl;	
}

AForm::AForm( const std::string name, bool isSigned, const int gradeToSign, const int gradeToExecute )
	: _name(name), _isSigned(isSigned), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute) 
{
	this->checkGrade(gradeToSign);
	this->checkGrade(gradeToExecute);

	std::cout << CYAN << " >>> Abstract Form constructor called <<< " << RESET << std::endl;
}

AForm::AForm( const AForm &other )
	: _name(other._name), _isSigned(other._isSigned), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute)
{
	std::cout << CYAN << " >>> Abstract Form copy constructor called <<< " << RESET << std::endl;
}

AForm &AForm::operator=( const AForm &other )
{
	if (this != &other) {
		_isSigned = other._isSigned;
	}
	return (*this);
}

AForm::~AForm( void )
{
	std::cout << RED << " >>> Abstract Form destructor called <<< " << RESET << std::endl;
}


// Getters
const std::string	AForm::getName( void ) const
{
	return (this->_name);
}

bool	AForm::getState( void ) const
{
	return (this->_isSigned);
}

int		AForm::getGradeToSign( void ) const
{
	return (this->_gradeToSign);
}

int		AForm::getGradeToExecute( void ) const
{
	return (this->_gradeToExecute);
}


// Member functions / methods
void	AForm::beSigned(Bureaucrat &bureaucrat)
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
		throw AForm::FormAlreadySignedException();
	else if (bureaucrat.getGrade() > this->_gradeToSign)
		throw GradeTooLowException("\n\n\033[1;33mException: \033[0mBureaucrat grade is \033[1;31mtoo low\033[0m. Cannot sign form.\n");
}

void	AForm::execute(const Bureaucrat &executor) const
{
	if (!this->_isSigned)
		throw AForm::FormNotSignedException();
	
	if (executor.getGrade() > this->_gradeToExecute)
		throw GradeTooLowException("\n\n\033[1;33mException: \033[0mBureaucrat grade is \033[1;31mtoo low\033[0m. Cannot execute form.\n");
	
	executeAction();
}

void	AForm::checkGrade(int grade)
{
	if (grade < MAX)
		throw AForm::GradeTooHighException();
	else if (grade > MIN)
		throw GradeTooLowException("\n\n\033[1;33mException: \033[0mForm grade is \033[1;31mtoo low\033[0m.\n");
}


// Exceptions
const char *AForm::GradeTooHighException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mForm grade is \033[1;31mtoo high\033[0m.\n");
}

AForm::GradeTooLowException::GradeTooLowException(const std::string &message) 
	: _message(message)
{
}

AForm::GradeTooLowException::~GradeTooLowException() throw()
{
}

const char *AForm::GradeTooLowException::what() const throw()
{
	return (_message.c_str());
}

const char *AForm::FormAlreadySignedException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mForm is already signed.\n");
}

const char *AForm::FormNotSignedException::what() const throw()
{
	return ("\n\n\033[1;33mException: \033[0mForm is not signed. Cannot execute form.\n");
}


// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const AForm &aform)
{
	out << BROWNISH << "===== Form ====="
		<< WHITE << "\nName: " << RED << aform.getName()
		<< WHITE << "\nSigned: " << RED << (aform.getState() ? "Yes" : "No")
		<< WHITE << "\nGrade to sign: " << RED << aform.getGradeToSign()
		<< WHITE << "\nGrade to execute: " << RED << aform.getGradeToExecute() << "\n" << RESET;
	return (out);
}
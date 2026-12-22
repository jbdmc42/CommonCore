#include "ShrubberyCreationForm.hpp"

ShrubberyCreationForm::ShrubberyCreationForm( void )
	: AForm("Shrubbery Creation Form", false, 145, 137), _target("None")
{
	std::cout << CYAN << " >>> Default Shrubbery Creation Form constructor called <<< " << RESET << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm( const std::string &target )
	: AForm("Shrubbery Creation Form", false, 145, 137), _target(target)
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
		_target = other._target;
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
void	ShrubberyCreationForm::executeAction(void) const
{
	std::ofstream	file("christmas_tree");
	
	if (!file.is_open())
		throw FilestreamErrorException("\n\n\033[1;33mException: \033[0mCouldn't open file.\n");
	
	
}

// Exceptions
ShrubberyCreationForm::FilestreamErrorException::FilestreamErrorException(const std::string &message)
	: _message(message)
{
}

ShrubberyCreationForm::FilestreamErrorException::~FilestreamErrorException() throw()
{
}

const char *ShrubberyCreationForm::FilestreamErrorException::what() const throw()
{
	return (_message.c_str());
}

// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const ShrubberyCreationForm &shrubberycreationform)
{
	// Call getters to 'out' with '<<'
	return (out);
}

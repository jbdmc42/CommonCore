#ifndef SHRUBBERYCREATIONFORM_HPP
#define SHRUBBERYCREATIONFORM_HPP

// Color Macro Definition
#define CYAN "\033[1;36m"
#define PURPLE "\033[1;35m"
#define BROWNISH "\033[1;33m"
#define RED "\033[1;31m"
#define WHITE "\033[1;0m"
#define RESET "\033[0m"

// Standard C++ Libraries
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>

#include "AForm.hpp"

// Classes
class AForm;

class ShrubberyCreationForm : public AForm
{
	private:
		std::string	_target;

	protected:
		virtual void	executeAction(void) const;

	public:
		// Orthodox Canonical Form ==> Constructor | Copy constructor | Copy assignment constructor | Destructor
		ShrubberyCreationForm(void);
		ShrubberyCreationForm(const std::string &target);
		ShrubberyCreationForm(const ShrubberyCreationForm &other);
		ShrubberyCreationForm &operator=(const ShrubberyCreationForm &other);
		~ShrubberyCreationForm(void);

		// Setters

		// Getters

		// Member Functions / Methods

		// Exceptions
		class	FilestreamErrorException : public std::exception
		{
			private:
				std::string	_message;

			public:
				explicit FilestreamErrorException(const std::string &message);
				virtual	~FilestreamErrorException() throw();
				virtual const char *what() const throw();
		};
};

// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const ShrubberyCreationForm &shrubberycreationform);


#endif

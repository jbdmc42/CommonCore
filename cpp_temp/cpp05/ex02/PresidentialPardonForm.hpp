#ifndef PRESIDENTIALPARDONFORM_HPP
#define PRESIDENTIALPARDONFORM_HPP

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

class PresidentialPardonForm : public AForm
{
	private:
		std::string	_target;

	protected:
		virtual void	executeAction(void) const;

	public:
		// Orthodox Canonical Form ==> Constructor | Copy constructor | Copy assignment constructor | Destructor
		PresidentialPardonForm(void);
		PresidentialPardonForm(const std::string &target);
		PresidentialPardonForm(const PresidentialPardonForm &other);
		PresidentialPardonForm &operator=(const PresidentialPardonForm &other);
		~PresidentialPardonForm(void);

		// Setters

		// Getters

		// Member Functions / Methods

		// Exceptions
};

// Insertion Operator Overload
std::ostream &operator<<(std::ostream &out, const PresidentialPardonForm &presidentialpardonform);


#endif

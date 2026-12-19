#ifndef FORM_HPP
#define FORM_HPP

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

// Classes
class Form
{
	private:
		const std::string	_name;
		bool				_isSigned;
		const int			_gradeToSign;
		const int			_gradeToExecute;

	public:
		Form(const std::string name, bool isSigned, const int gradeToSign, const int gradeToExecute);
		Form(const Form &other);
		Form &operator=(const Form &other);
		~Form(void);

		// Getters
		const std::string	getName(void) const;
		bool				getState(void) const;
		const int			getGradeToSign(void) const;
		const int			getGradeToExecute(void) const;

		// Exceptions
		class	GradeTooHighException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};

		class	GradeTooLowException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
};

std::ostream &operator<<(std::ostream &out, const Form &form);

#endif
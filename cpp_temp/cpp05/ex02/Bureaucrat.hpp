#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#define CYAN "\033[1;36m"
#define PURPLE "\033[1;35m"
#define BROWNISH "\033[1;33m"
#define RED "\033[1;31m"
#define WHITE "\033[1;0m"
#define RESET "\033[0m"

#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#include <fstream>
#include <ctime>

#include "Form.hpp"

// Classes
class Form;

class Bureaucrat
{
	private:
		const std::string	_name;
		int					_grade;

	public:
		Bureaucrat(void);
		Bureaucrat(const std::string name, int grade);
		Bureaucrat(const Bureaucrat &other);
		Bureaucrat &operator=(const Bureaucrat &other);
		~Bureaucrat(void);

		// Getters
		const std::string	getName(void) const;
		int					getGrade(void) const;

		// Member functions / methods
		void	incrementGrade(void);
		void	decrementGrade(void);
		void	signForm(Form &form);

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

std::ostream &operator<<(std::ostream &out, const Bureaucrat &bureaucrat);

#endif
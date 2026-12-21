#ifndef AFORM_HPP
#define AFORM_HPP

// Color Macro Definition
#define CYAN "\033[1;36m"
#define PURPLE "\033[1;35m"
#define BROWNISH "\033[1;33m"
#define RED "\033[1;31m"
#define WHITE "\033[1;0m"
#define RESET "\033[0m"

#define MAX 1
#define MIN 150

// Standard C++ Libraries
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <exception>

#include "Bureaucrat.hpp"

// Classes
class Bureaucrat;

class AForm
{
	private:
		const std::string	_name;
		bool				_isSigned;
		const int			_gradeToSign;
		const int			_gradeToExecute;

	protected:
		virtual void	executeAction(void) const = 0;

	public:
		AForm(void);
		AForm(const std::string name, bool isSigned, const int gradeToSign, const int gradeToExecute);
		AForm(const AForm &other);
		AForm &operator=(const AForm &other);
		~AForm(void);

		// Getters
		const std::string	getName(void) const;
		bool	getState(void) const;
		int		getGradeToSign(void) const;
		int		getGradeToExecute(void) const;

		// Member functions / methods
		void	beSigned(Bureaucrat &bureaucrat);
		/* Note:
		** passing a reference to a Bureaucrat type object instead of a pointer
		** or an actual object prevents us from having to verify NULL pointers
		** and from unnecessarily copying an entire object.
		*/
		void	execute(const Bureaucrat &executor) const;

		/* Not a mandatory function, used to throw exceptions and reduce repetitive code */
		void	checkGrade(int grade);

		// Exceptions
		class	GradeTooHighException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};

		class	GradeTooLowException : public std::exception
		{
			private:
				std::string	_message;

			public:
				/* 
				**  The 'explicit' keywork is used so we prevent the user from trying to
				** do an implicit type conversion:
				**    IMPLICIT CLASS:
				**   Example obj(42);		// Valid 
				**   Example obj = 42;		// Valid
				**
				**    EXPLICIT CLASS:
				**   Example obj(42);		// Valid
				**   Example obg = 42;		// Compilation error
				**
				**  We use 'explicit' so that we do not convert an ordinary string into a
				** GradeTooLowException type object (we do not create an object)
				*/
				explicit GradeTooLowException(const std::string &message);
        		virtual ~GradeTooLowException() throw();
				virtual const char *what() const throw();
		};

		class	FormAlreadySignedException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};

		class	FormNotSignedException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
};

std::ostream &operator<<(std::ostream &out, const AForm &aform);

#endif
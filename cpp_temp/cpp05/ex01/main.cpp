#include "Bureaucrat.hpp"

int	main(void)
{
	Bureaucrat signer("John", 16);
	Form toSign("Bank Transfer", false, 15, 15);

	try
	{
		signer.signForm(toSign);
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	signer.incrementGrade();

	try
	{
		signer.signForm(toSign);
		signer.signForm(toSign);
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	return (0);
}
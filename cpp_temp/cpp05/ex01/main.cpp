#include "Bureaucrat.hpp"

int	main(void)
{
	Bureaucrat signer("John", 10);
	Form toSign("Bank Transfer", false, 15, 15);

	signer.signForm(toSign);
	return (0);
}
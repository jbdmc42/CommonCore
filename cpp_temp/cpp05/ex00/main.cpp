#include "Bureaucrat.hpp"

int	main(void)
{
	// 1. Working value
	std::cout << BROWNISH << "=============== TEST 1 ===============>\n" << RESET << std::endl;
	try
	{
		Bureaucrat first("John", 75);

		std::cout << "\n\tBureaucrat " << PURPLE << first.getName() << RESET << " created!\n" << std::endl;

		std::cout << first << std::endl;

		first.incrementGrade();
		first.decrementGrade();
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}


	// 2. Value too high
	std::cout << BROWNISH << "\n=============== TEST 2 ===============>\n" << RESET << std::endl;
	try
	{
		Bureaucrat second("Maria", 0);

		std::cout << "\n\tBureaucrat " << PURPLE << second.getName() << RESET << " created!\n" << std::endl;

		std::cout << second << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}


	// 3. Value too low
	std::cout << BROWNISH << "\n=============== TEST 3 ===============>\n" << RESET << std::endl;
	try
	{
		Bureaucrat third("Chester", 151);

		std::cout << "\n\tBureaucrat " << PURPLE << third.getName() << RESET << " created!\n" << std::endl;

		std::cout << third << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}


	// 4. Incrementing to a grade too high
	std::cout << BROWNISH << "\n=============== TEST 4 ===============>\n" << RESET << std::endl;
	try
	{
		Bureaucrat fourth("Ben", 1);

		std::cout << "\n\tBureaucrat " << PURPLE << fourth.getName() << RESET << " created!\n" << std::endl;

		std::cout << fourth << std::endl;

		fourth.incrementGrade();
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}


	// 5. Decrementing to a grade too low
	std::cout << BROWNISH << "\n=============== TEST 5 ===============>\n" << RESET << std::endl;
	try
	{
		Bureaucrat fifth("Luke", 150);

		std::cout << "\n\tBureaucrat " << PURPLE << fifth.getName() << RESET << " created!\n" << std::endl;

		std::cout << fifth << std::endl;

		fifth.decrementGrade();
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	// 6. Testing the insertion operator overload
	std::cout << BROWNISH << "\n=============== TEST 6 ===============>\n" << RESET << std::endl;
	try
	{
		Bureaucrat	sixth("Gabriella", 65);
		
		std::cout << sixth << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	
	return (0);
}
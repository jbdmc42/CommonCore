#include "Zombie.hpp"

int	main(void) {
	std::string	zombieName;
	std::string	option;
	Zombie*		zombie;

	while (zombieName.empty()) {
		std::cout << PURPLE << "\nChoose a name for your zombie" 
				  << WHITE << ": " << RESET;
		std::getline(std::cin, zombieName);
		if (!zombieName.empty()) {
			std::cout << CYAN << ">>> Name saved successfully <<<" << RESET << std::endl;
			while (option.empty()) {
				std::cout << PURPLE << "\nDo you want to create a" 
						  << CYAN << " HEAP " 
						  << PURPLE << "or"
						  << CYAN << " STACK "
						  << PURPLE << "zombie" 
						  << WHITE << "?" 
						  << PURPLE << "\n> " << RESET;
				std::getline(std::cin, option);
				if (option == "HEAP" || option == "STACK") {
					if (option == "HEAP") {
						std::cout << CYAN << "\n========== Creating "
							<< RED << "HEAP"
							<< CYAN << " zombie ==========\n" << RESET << std::endl;

						zombie = newZombie(zombieName);

						std::cout << CYAN << "\nTo test the heap zombie's "
							<< RED << "persistence"
							<< CYAN << ", type"
							<< RED << " any character "
							<< CYAN << "to make it talk, or type"
							<< RED << " KILL "
							<< CYAN << "to manually destroy it."
							<< RESET << std::endl;

						while (option != "KILL") {
							std::cout << CYAN << "\n> " << RESET;

							if (!std::getline(std::cin, option))
								break;
							if (option != "KILL")
								zombie->announce();
						}

						std::cout << CYAN << "\n========== Deleting "
							<< RED << "HEAP"
							<< CYAN << " zombie ==========\n" << RESET << std::endl;

						delete zombie;
						zombie = NULL;
					}
					else if (option == "STACK") {
						std::cout << CYAN << "\n========== Creating "
							<< RED << "STACK"
							<< CYAN << " zombie ==========\n" << RESET << std::endl;

						randomChump(zombieName);

						std::cout << PURPLE << "\nThe stack zombie no longer exists "
							<< "because it was automatically destroyed when "
							<< RED << "randomChump()"
							<< PURPLE << " returned."
							<< RESET << std::endl;
					}
					return (0);
				}
				std::cout << RED << "\nError"
						  << WHITE << ": "
						  << RED << "please insert an option from the ones above"
						  << WHITE << ".\n" << RESET << std::endl;
				option.clear();
			}
		}
		std::cout << RED << "\nError"
				  << WHITE << ": "
				  << RED << "please insert a name for your zombie"
				  << WHITE << ".\n" << RESET << std::endl;
	}

}
#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"
#include "WrongCat.hpp"
#include <sstream>

int main(void)
{
	std::cout << RED
		<< "\n==================================================\n"
		<< "                  CPP04 EX01 TESTS\n"
		<< "==================================================\n"
		<< RESET;

	// =========================================================
	// BASIC CONSTRUCTION
	// =========================================================
	std::cout << RED
		<< "\n========== BASIC CONSTRUCTION ==========\n\n"
		<< RESET;

	Animal animal("Original Animal");
	Dog dog;
	Cat cat;

	std::cout << "\nTypes:\n";
	std::cout << "Animal: " << animal.getType() << std::endl;
	std::cout << "Dog:    " << dog.getType() << std::endl;
	std::cout << "Cat:    " << cat.getType() << std::endl;


	// =========================================================
	// MAKE SOUND
	// =========================================================
	std::cout << RED
		<< "\n========== MAKE SOUND TEST ==========\n\n"
		<< RESET;

	std::cout << "Animal:\n";
	animal.makeSound();

	std::cout << "\nDog:\n";
	dog.makeSound();

	std::cout << "\nCat:\n";
	cat.makeSound();


	// =========================================================
	// BRAIN CONSTRUCTION
	// =========================================================
	std::cout << RED
		<< "\n========== BRAIN TEST ==========\n\n"
		<< RESET;

	std::cout << "Dog Brain address: " << dog.getBrain() << std::endl;
	std::cout << "Cat Brain address: " << cat.getBrain() << std::endl;

	std::cout << "\nFirst Dog idea:\n";
	std::cout << dog.getBrain()->getIdeas()[0] << std::endl;

	std::cout << "\nLast Dog idea:\n";
	std::cout << dog.getBrain()->getIdeas()[99] << std::endl;


	// =========================================================
	// COPY CONSTRUCTOR
	// =========================================================
	std::cout << RED
		<< "\n========== COPY CONSTRUCTOR TEST ==========\n\n"
		<< RESET;

	std::cout << "Copying Animal...\n";
	Animal animalCopy(animal);

	// Set distinct contents BEFORE copying, not after.
	for (int i = 0; i < 100; i++)
	{
		std::ostringstream label;
		label << i;
		dog.getBrain()->getIdeas()[i] = "Dog original idea " + label.str();
		cat.getBrain()->getIdeas()[i] = "Cat original idea " + label.str();
	}

	std::cout << "Copying Dog...\n";
	Dog dogCopy(dog);

	std::cout << "Copying Cat...\n";
	Cat catCopy(cat);

	std::cout << "\nCopied types:\n";
	std::cout << "Animal copy: " << animalCopy.getType() << std::endl;
	std::cout << "Dog copy:    " << dogCopy.getType() << std::endl;
	std::cout << "Cat copy:    " << catCopy.getType() << std::endl;

	std::cout << "\nBrain addresses:\n";
	std::cout << "Original Dog Brain: " << dog.getBrain() << std::endl;
	std::cout << "Copied Dog Brain:   " << dogCopy.getBrain() << std::endl;

	std::cout << "\nOriginal Cat Brain: " << cat.getBrain() << std::endl;
	std::cout << "Copied Cat Brain:   " << catCopy.getBrain() << std::endl;


	// =========================================================
	// DEEP COPY - COPY CONSTRUCTOR
	// =========================================================
	std::cout << RED
		<< "\n========== DEEP COPY TEST ==========\n\n"
		<< RESET;

	bool dogCopyOK = dog.getBrain() != dogCopy.getBrain();
	bool catCopyOK = cat.getBrain() != catCopy.getBrain();

	for (int i = 0; i < 100; i++)
	{
		if (dog.getBrain()->getIdeas()[i] != dogCopy.getBrain()->getIdeas()[i])
			dogCopyOK = false;
		if (cat.getBrain()->getIdeas()[i] != catCopy.getBrain()->getIdeas()[i])
			catCopyOK = false;
	}

	dogCopy.getBrain()->getIdeas()[0] = "Modified Dog copy";
	catCopy.getBrain()->getIdeas()[99] = "Modified Cat copy";

	dogCopyOK = dogCopyOK && dog.getBrain()->getIdeas()[0] == "Dog original idea 0";
	catCopyOK = catCopyOK && cat.getBrain()->getIdeas()[99] == "Cat original idea 99";

	std::cout << "Original Dog idea: " << dog.getBrain()->getIdeas()[0] << std::endl;
	std::cout << "Copied Dog idea:   " << dogCopy.getBrain()->getIdeas()[0] << std::endl;
	std::cout << "Original Cat idea: " << cat.getBrain()->getIdeas()[99] << std::endl;
	std::cout << "Copied Cat idea:   " << catCopy.getBrain()->getIdeas()[99] << std::endl;
	std::cout << (dogCopyOK ? "SUCCESS: Dog copy has independent, copied contents.\n"
						  : "ERROR: Dog copy failed.\n");
	std::cout << (catCopyOK ? "SUCCESS: Cat copy has independent, copied contents.\n"
						  : "ERROR: Cat copy failed.\n");

	// =========================================================
	// ASSIGNMENT OPERATOR
	// =========================================================
	std::cout << RED
		<< "\n========== ASSIGNMENT OPERATOR TEST ==========\n\n"
		<< RESET;

	Animal animalAssigned("Different Animal");
	Dog dogAssigned;
	Cat catAssigned;

	animalAssigned = animal;
	dogAssigned = dog;
	catAssigned = cat;

	std::cout << "After assignment:\n";
	std::cout << "Animal: " << animalAssigned.getType() << std::endl;
	std::cout << "Dog:    " << dogAssigned.getType() << std::endl;
	std::cout << "Cat:    " << catAssigned.getType() << std::endl;


	// =========================================================
	// DEEP COPY - ASSIGNMENT
	// =========================================================
	std::cout << RED
		<< "\n========== ASSIGNMENT DEEP COPY TEST ==========\n\n"
		<< RESET;

	// Change the source and destination, then assign over existing storage.
	dog.getBrain()->getIdeas()[1] = "Assigned Dog Idea";
	cat.getBrain()->getIdeas()[1] = "Assigned Cat Idea";
	dogAssigned.getBrain()->getIdeas()[1] = "Old Dog destination";
	catAssigned.getBrain()->getIdeas()[1] = "Old Cat destination";

	dogAssigned = dog;
	catAssigned = cat;

	bool dogAssignOK = dog.getBrain() != dogAssigned.getBrain();
	bool catAssignOK = cat.getBrain() != catAssigned.getBrain();

	for (int i = 0; i < 100; i++)
	{
		if (dog.getBrain()->getIdeas()[i] != dogAssigned.getBrain()->getIdeas()[i])
			dogAssignOK = false;
		if (cat.getBrain()->getIdeas()[i] != catAssigned.getBrain()->getIdeas()[i])
			catAssignOK = false;
	}

	dogAssigned.getBrain()->getIdeas()[1] = "Modified Assigned Dog Idea";
	catAssigned.getBrain()->getIdeas()[1] = "Modified Assigned Cat Idea";

	dogAssignOK = dogAssignOK && dog.getBrain()->getIdeas()[1] == "Assigned Dog Idea";
	catAssignOK = catAssignOK && cat.getBrain()->getIdeas()[1] == "Assigned Cat Idea";

	std::cout << "Original Dog idea: " << dog.getBrain()->getIdeas()[1] << std::endl;
	std::cout << "Assigned Dog idea: " << dogAssigned.getBrain()->getIdeas()[1] << std::endl;
	std::cout << "Original Cat idea: " << cat.getBrain()->getIdeas()[1] << std::endl;
	std::cout << "Assigned Cat idea: " << catAssigned.getBrain()->getIdeas()[1] << std::endl;
	std::cout << (dogAssignOK ? "SUCCESS: Dog assignment is a deep copy.\n"
							  : "ERROR: Dog assignment failed.\n");
	std::cout << (catAssignOK ? "SUCCESS: Cat assignment is a deep copy.\n"
							  : "ERROR: Cat assignment failed.\n");

	// =========================================================
	// SELF ASSIGNMENT
	// =========================================================
	std::cout << RED
		<< "\n========== SELF ASSIGNMENT TEST ==========\n\n"
		<< RESET;

	Dog &samedog = dog;
	dog = samedog;
	Cat &samecat = cat;
	cat = samecat;
	Animal &sameanimal = animal;
	animal = sameanimal;

	bool selfOK = dog.getBrain()->getIdeas()[1] == "Assigned Dog Idea"
		&& cat.getBrain()->getIdeas()[1] == "Assigned Cat Idea";
	std::cout << (selfOK ? "SUCCESS: Self-assignment preserved contents.\n"
						 : "ERROR: Self-assignment changed contents.\n");

	std::cout << "\nTypes after self-assignment:\n";
	std::cout << "Animal: " << animal.getType() << std::endl;
	std::cout << "Dog:    " << dog.getType() << std::endl;
	std::cout << "Cat:    " << cat.getType() << std::endl;


	// =========================================================
	// POLYMORPHISM
	// =========================================================
	std::cout << RED
		<< "\n========== POLYMORPHISM TEST ==========\n\n"
		<< RESET;

	const Animal *animalPtr;

	animalPtr = &animal;

	std::cout << "Animal pointer -> Animal:\n";
	std::cout << "Type: " << animalPtr->getType() << std::endl;
	animalPtr->makeSound();

	animalPtr = &dog;

	std::cout << "\nAnimal pointer -> Dog:\n";
	std::cout << "Type: " << animalPtr->getType() << std::endl;
	animalPtr->makeSound();

	animalPtr = &cat;

	std::cout << "\nAnimal pointer -> Cat:\n";
	std::cout << "Type: " << animalPtr->getType() << std::endl;
	animalPtr->makeSound();


	// =========================================================
	// ANIMAL ARRAY
	// =========================================================
	std::cout << RED
		<< "\n========== ANIMAL ARRAY TEST ==========\n\n"
		<< RESET;

	const int SIZE = 10;
	const Animal *animals[SIZE];

	std::cout << "Creating 5 Dogs and 5 Cats...\n\n";

	for (int i = 0; i < SIZE / 2; i++)
		animals[i] = new Dog();

	for (int i = SIZE / 2; i < SIZE; i++)
		animals[i] = new Cat();

	std::cout << "Testing every Animal in the array:\n\n";

	for (int i = 0; i < SIZE; i++)
	{
		std::cout << "Animal [" << i << "] -> "
				  << animals[i]->getType() << ": ";

		animals[i]->makeSound();
	}


	// =========================================================
	// DELETE AS ANIMALS
	// =========================================================
	std::cout << RED
		<< "\n========== DELETE AS ANIMAL TEST ==========\n\n"
		<< RESET;

	std::cout << "Deleting every Animal through Animal pointers...\n\n";

	for (int i = 0; i < SIZE; i++)
	{
		delete animals[i];
		animals[i] = NULL;
	}

	std::cout << "\nAll Animals deleted.\n";


	// =========================================================
	// DESTRUCTOR / CHAINING TEST
	// =========================================================
	std::cout << RED
		<< "\n========== DESTRUCTOR / CHAINING TEST ==========\n\n"
		<< RESET;

	{
		std::cout << "Creating temporary Dog...\n\n";
		Dog temporaryDog;

		std::cout << "\nCreating temporary Cat...\n\n";
		Cat temporaryCat;

		std::cout << "\nLeaving scope...\n";
	}

	std::cout << RED << "\n========== COPY REMAINS VALID AFTER SOURCE DESTRUCTION ==========\n\n" << RESET;

	Dog survivor;
	{
		Dog temporary;
		temporary.getBrain()->getIdeas()[99] = "Surviving dog idea";
		survivor = temporary;
	}
	Cat *catSurvivor;
	{
		Cat temporary;
		temporary.getBrain()->getIdeas()[99] = "Surviving cat idea";
		catSurvivor = new Cat(temporary);
	}
	bool lifetimeOK = survivor.getBrain()->getIdeas()[99] == "Surviving dog idea"
		&& catSurvivor->getBrain()->getIdeas()[99] == "Surviving cat idea";
	delete catSurvivor;
	std::cout << (lifetimeOK ? "SUCCESS: Copies survive source destruction.\n"
							   : "ERROR: Lifetime test failed.\n");

	std::cout << "\nConst access test:\n";
	const Dog &readOnlyDog = dog;
	const Cat &readOnlyCat = cat;
	std::cout << readOnlyDog.getBrain()->getIdeas()[0] << std::endl;
	std::cout << readOnlyCat.getBrain()->getIdeas()[0] << std::endl;
	// If you add const getter overloads, uncommenting either of these
	// should fail compilation:
	// readOnlyDog.getBrain()->getIdeas()[0] = "Invalid mutation";
	// readOnlyCat.getBrain()->getIdeas()[0] = "Invalid mutation";

	std::cout << "\nWrong hierarchy regression test:\n";
	WrongCat wrongCat;
	const WrongAnimal &wrong = wrongCat;
	wrong.makeSound(); // WrongAnimal sound

	std::cout << RED
		<< "\n==================================================\n"
		<< "                    END TESTS\n"
		<< "==================================================\n\n"
		<< RESET;

	return (!(dogCopyOK && catCopyOK && dogAssignOK && catAssignOK
		&& selfOK && lifetimeOK));
}

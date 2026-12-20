#include "ClapTrap.hpp"

int main(void)
{
    std::cout << RED
        << "\n==================================================\n"
        << "                 CLAPTRAP TESTS\n"
        << "==================================================\n"
        << RESET;

    // =========================================================
    // BASIC CONSTRUCTION
    // =========================================================
    std::cout << RED
        << "\n========== BASIC CLAPTRAP TEST ==========\n\n"
        << RESET;

    ClapTrap Sheriff("Sheriff");

    // Expected: 10 HP, 10 energy points, 0 attack damage.
    Sheriff.debug_func();

    // =========================================================
    // ATTACK
    // =========================================================
    std::cout << RED
        << "\n========== ATTACK TEST ==========\n\n"
        << RESET;

    Sheriff.attack("Bandit");
    Sheriff.debug_func();

    // =========================================================
    // DAMAGE / REPAIR
    // =========================================================
    std::cout << RED
        << "\n========== DAMAGE / REPAIR TEST ==========\n\n"
        << RESET;

    Sheriff.takeDamage(4);
    Sheriff.debug_func();

    Sheriff.beRepaired(2);
    Sheriff.debug_func();

    // =========================================================
    // DEATH
    // =========================================================
    std::cout << RED
        << "\n========== DEATH TEST ==========\n\n"
        << RESET;

    Sheriff.takeDamage(1000);
    Sheriff.debug_func();

    // Both should fail because Sheriff is dead.
    Sheriff.attack("Bandit");
    Sheriff.beRepaired(10);
    Sheriff.debug_func();

    // =========================================================
    // RESET
    // =========================================================
    std::cout << RED
        << "\n========== RESET TEST ==========\n\n"
        << RESET;

    Sheriff.reset();

    // Expected: 10 HP, 10 energy points, 0 attack damage.
    Sheriff.debug_func();

    // =========================================================
    // ENERGY
    // =========================================================
    std::cout << RED
        << "\n========== ENERGY TEST ==========\n\n"
        << RESET;

    // 10 energy points -> 10 attacks.
    for (int i = 0; i < 10; i++)
        Sheriff.attack("Bandit");

    Sheriff.debug_func();

    // Both should fail because energy is 0.
    Sheriff.attack("Bandit");
    Sheriff.beRepaired(1);
    Sheriff.debug_func();

    // =========================================================
    // COPY CONSTRUCTOR
    // =========================================================
    std::cout << RED
        << "\n========== COPY CONSTRUCTOR TEST ==========\n\n"
        << RESET;

    ClapTrap Original("Original");

    Original.takeDamage(3);
    Original.attack("Bandit");

    std::cout << "Creating Copy from Original...\n";

    ClapTrap Copy(Original);

    std::cout << "\nOriginal:\n";
    Original.debug_func();

    std::cout << "Copy:\n";
    Copy.debug_func();

    // =========================================================
    // ASSIGNMENT OPERATOR
    // =========================================================
    std::cout << RED
        << "\n========== ASSIGNMENT OPERATOR TEST ==========\n\n"
        << RESET;

    ClapTrap Assigned("Assigned");

    std::cout << "Before assignment:\n";
    Assigned.debug_func();

    Assigned = Original;

    std::cout << "After assignment:\n";
    Assigned.debug_func();

    // =========================================================
    // SELF ASSIGNMENT
    // =========================================================
    std::cout << RED
        << "\n========== SELF ASSIGNMENT TEST ==========\n\n"
        << RESET;

    // Use a reference to avoid Clang's direct self-assignment warning.
    const ClapTrap &assRef = Assigned;
    Assigned = assRef;

    Assigned.debug_func();

    // =========================================================
    // ASSIGNMENT CHAINING
    // =========================================================
    std::cout << RED
        << "\n========== ASSIGNMENT CHAINING TEST ==========\n\n"
        << RESET;

    ClapTrap First("First");
    ClapTrap Second("Second");

    First = Second = Original;

    std::cout << "First:\n";
    First.debug_func();

    std::cout << "Second:\n";
    Second.debug_func();

    // =========================================================
    // DESTRUCTOR
    // =========================================================
    std::cout << RED
        << "\n========== DESTRUCTOR TEST ==========\n\n"
        << RESET;

    {
        ClapTrap Temporary("Temporary");

        Temporary.attack("Bandit");
    }

    // Temporary should have been destroyed at the end of its scope.

    std::cout << RED
        << "\n==================================================\n"
        << "                    END TESTS\n"
        << "==================================================\n\n"
        << RESET;

    return (0);
}
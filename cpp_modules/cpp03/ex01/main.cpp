#include "ScavTrap.hpp"

int main(void)
{
    std::cout << RED
        << "\n==================================================\n"
        << "                 SCAVTRAP TESTS\n"
        << "==================================================\n"
        << RESET;

    // =========================================================
    // BASIC CONSTRUCTION
    // =========================================================
    std::cout << RED
        << "\n========== BASIC SCAVTRAP TEST ==========\n\n"
        << RESET;

    ScavTrap Sheriff("Sheriff");

    // Expected: 100 HP, 50 energy points, 20 attack damage.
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
    // GUARD GATE
    // =========================================================
    std::cout << RED
        << "\n========== GUARD GATE TEST ==========\n\n"
        << RESET;

    Sheriff.guardGate();

    // =========================================================
    // DAMAGE / REPAIR
    // =========================================================
    std::cout << RED
        << "\n========== DAMAGE / REPAIR TEST ==========\n\n"
        << RESET;

    Sheriff.takeDamage(30);
    Sheriff.debug_func();

    Sheriff.beRepaired(10);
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

    // Expected: 100 HP, 50 energy points, 20 attack damage.
    Sheriff.debug_func();

    // =========================================================
    // ENERGY
    // =========================================================
    std::cout << RED
        << "\n========== ENERGY TEST ==========\n\n"
        << RESET;

    // 50 energy points -> 50 attacks.
    for (int i = 0; i < 50; i++)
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

    ScavTrap Original("Original");

    Original.takeDamage(25);
    Original.attack("Bandit");

    std::cout << "Creating Copy from Original...\n";

    ScavTrap Copy(Original);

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

    ScavTrap Assigned("Assigned");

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
    const ScavTrap &assRef = Assigned;
    Assigned = assRef;

    Assigned.debug_func();

    // =========================================================
    // ASSIGNMENT CHAINING
    // =========================================================
    std::cout << RED
        << "\n========== ASSIGNMENT CHAINING TEST ==========\n\n"
        << RESET;

    ScavTrap First("First");
    ScavTrap Second("Second");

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
        ScavTrap Temporary("Temporary");

        Temporary.guardGate();
    }

    // Temporary should have been destroyed at the end of its scope.

    std::cout << RED
        << "\n==================================================\n"
        << "                    END TESTS\n"
        << "==================================================\n\n"
        << RESET;

    return (0);
}
#include "Bureaucrat.hpp"
#include <exception>

static void title(const std::string &name)
{
    std::cout << BROWNISH
        << "\n=============== " << name << " ===============>\n"
        << RESET << std::endl;
}

int main(void)
{
    // 1. Valid construction and grade modification
    title("TEST 1 - VALID CONSTRUCTION");

    try
    {
        Bureaucrat first("John", 75);

        std::cout << first << std::endl;

        first.incrementGrade();
        std::cout << "Expected grade: 74\n" << first << std::endl;

        first.decrementGrade();
        std::cout << "Expected grade: 75\n" << first << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 2. Invalid construction - grade too high
    title("TEST 2 - GRADE TOO HIGH");

    try
    {
        Bureaucrat second("Maria", 0);

        std::cout << second << std::endl;
        std::cout << RED << "ERROR: Expected an exception!"
            << RESET << std::endl;
    }
    catch (const Bureaucrat::GradeTooHighException &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 3. Invalid construction - grade too low
    title("TEST 3 - GRADE TOO LOW");

    try
    {
        Bureaucrat third("Chester", 151);

        std::cout << third << std::endl;
        std::cout << RED << "ERROR: Expected an exception!"
            << RESET << std::endl;
    }
    catch (const Bureaucrat::GradeTooLowException &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 4. Incrementing beyond the highest grade
    title("TEST 4 - INCREMENT LIMIT");

    try
    {
        Bureaucrat fourth("Ben", 2);

        std::cout << fourth << std::endl;

        fourth.incrementGrade();
        std::cout << "Expected grade: 1\n" << fourth << std::endl;

        try
        {
            fourth.incrementGrade();
            std::cout << RED << "ERROR: Expected an exception!"
                << RESET << std::endl;
        }
        catch (const Bureaucrat::GradeTooHighException &e)
        {
            std::cout << e.what() << std::endl;
        }

        // Grade must remain 1 after the exception
        std::cout << "Expected grade after exception: 1\n"
            << fourth << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 5. Decrementing beyond the lowest grade
    title("TEST 5 - DECREMENT LIMIT");

    try
    {
        Bureaucrat fifth("Luke", 149);

        std::cout << fifth << std::endl;

        fifth.decrementGrade();
        std::cout << "Expected grade: 150\n" << fifth << std::endl;

        try
        {
            fifth.decrementGrade();
            std::cout << RED << "ERROR: Expected an exception!"
                << RESET << std::endl;
        }
        catch (const Bureaucrat::GradeTooLowException &e)
        {
            std::cout << e.what() << std::endl;
        }

        // Grade must remain 150 after the exception
        std::cout << "Expected grade after exception: 150\n"
            << fifth << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 6. Insertion operator and const getters
    title("TEST 6 - INSERTION OPERATOR");

    try
    {
        const Bureaucrat sixth("Gabriella", 65);

        std::cout << sixth << std::endl;

        std::cout << "Name: " << sixth.getName() << std::endl;
        std::cout << "Grade: " << sixth.getGrade() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 7. Copy constructor
    title("TEST 7 - COPY CONSTRUCTOR");

    try
    {
        Bureaucrat Original("Original", 50);
        Bureaucrat Copy(Original);

        std::cout << "Original: " << Original << std::endl;
        std::cout << "Copy: " << Copy << std::endl;

        Copy.incrementGrade();

        // Changing Copy must not affect Original
        std::cout << "\nAfter incrementing Copy:\n" << std::endl;

        std::cout << "Original: " << Original << std::endl;
        std::cout << "Copy: " << Copy << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 8. Copy assignment operator
    title("TEST 8 - ASSIGNMENT OPERATOR");

    try
    {
        Bureaucrat Original("Original", 25);
        Bureaucrat Assigned("Assigned", 100);

        std::cout << "Before assignment:\n"
            << Assigned << std::endl;

        Assigned = Original;

        // Name remains Assigned because it is const
        // Grade becomes 25
        std::cout << "\nAfter assignment:\n"
            << Assigned << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 9. Self-assignment
    title("TEST 9 - SELF ASSIGNMENT");

    try
    {
        Bureaucrat Assigned("Assigned", 42);

        std::cout << "Before assignment:\n"
            << Assigned << std::endl;

        // Avoid Clang's direct self-assignment warning
        const Bureaucrat &assRef = Assigned;
        Assigned = assRef;

        std::cout << "\nAfter assignment:\n"
            << Assigned << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 10. Assignment chaining
    title("TEST 10 - ASSIGNMENT CHAINING");

    try
    {
        Bureaucrat Original("Original", 10);
        Bureaucrat First("First", 50);
        Bureaucrat Second("Second", 100);

        First = Second = Original;

        // All grades should be 10, but names must remain unchanged
        std::cout << Original << std::endl;
        std::cout << First << std::endl;
        std::cout << Second << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 11. Destructor
    title("TEST 11 - DESTRUCTOR");

    try
    {
        Bureaucrat Temporary("Temporary", 42);

        std::cout << Temporary << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // Temporary should have been destroyed by now

    title("END OF TESTS");

    return (0);
}
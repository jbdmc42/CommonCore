#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <exception>

static void title(const std::string &name)
{
    std::cout << BROWNISH
        << "\n=============== " << name << " ===============>\n"
        << RESET << std::endl;
}

static void testInvalidForm(int gradeToSign, int gradeToExecute)
{
    try
    {
        Form Invalid("Invalid Form", false, gradeToSign, gradeToExecute);

        std::cout << Invalid << std::endl;

        std::cout << RED << "ERROR: Expected an exception!"
            << RESET << std::endl;
    }
    catch (const Form::GradeTooHighException &e)
    {
        std::cout << e.what() << std::endl;
    }
    catch (const Form::GradeTooLowException &e)
    {
        std::cout << e.what() << std::endl;
    }
}

int main(void)
{
    // 1. Valid construction
    title("TEST 1 - VALID CONSTRUCTION");

    try
    {
        Bureaucrat signer("John", 15);
        Form toSign("Bank Transfer", false, 15, 15);

        std::cout << signer << std::endl;
        std::cout << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 2. Invalid Bureaucrat - grade too high
    title("TEST 2 - INVALID BUREAUCRAT HIGH");

    try
    {
        Bureaucrat signer("John", 0);

        std::cout << signer << std::endl;
        std::cout << RED << "ERROR: Expected an exception!"
            << RESET << std::endl;
    }
    catch (const Bureaucrat::GradeTooHighException &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 3. Invalid Bureaucrat - grade too low
    title("TEST 3 - INVALID BUREAUCRAT LOW");

    try
    {
        Bureaucrat signer("John", 151);

        std::cout << signer << std::endl;
        std::cout << RED << "ERROR: Expected an exception!"
            << RESET << std::endl;
    }
    catch (const Bureaucrat::GradeTooLowException &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 4. Invalid signing grade - too high
    title("TEST 4 - SIGNING GRADE TOO HIGH");

    testInvalidForm(0, 15);

    // 5. Invalid signing grade - too low
    title("TEST 5 - SIGNING GRADE TOO LOW");

    testInvalidForm(151, 15);

    // 6. Invalid execution grade - too high
    title("TEST 6 - EXECUTION GRADE TOO HIGH");

    testInvalidForm(15, 0);

    // 7. Invalid execution grade - too low
    title("TEST 7 - EXECUTION GRADE TOO LOW");

    testInvalidForm(15, 151);

    // 8. Valid grade boundaries
    title("TEST 8 - VALID GRADE BOUNDARIES");

    try
    {
        Form First("First Form", false, 1, 150);
        Form Second("Second Form", false, 150, 1);

        std::cout << First << std::endl;
        std::cout << Second << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 9. Signing with exactly the required grade
    title("TEST 9 - SIGNING WITH EXACT GRADE");

    try
    {
        Bureaucrat signer("John", 15);
        Form toSign("Bank Transfer", false, 15, 15);

        std::cout << signer << std::endl;

        std::cout << "\nBefore signing:\n"
            << toSign << std::endl;

        signer.signForm(toSign);

        std::cout << "\nAfter signing:\n"
            << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 10. Signing with a higher grade than required
    title("TEST 10 - SIGNING WITH HIGHER GRADE");

    try
    {
        Bureaucrat signer("Maria", 5);
        Form toSign("Authorization", false, 30, 30);

        std::cout << signer << std::endl;
        std::cout << toSign << std::endl;

        signer.signForm(toSign);

        std::cout << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 11. Signing with an insufficient grade
    title("TEST 11 - INSUFFICIENT GRADE");

    try
    {
        Bureaucrat signer("John", 16);
        Form toSign("Bank Transfer", false, 15, 15);

        std::cout << signer << std::endl;

        // Must fail and remain unsigned
        signer.signForm(toSign);

        std::cout << toSign << std::endl;

        // Grade becomes 15
        signer.incrementGrade();

        std::cout << "\nAfter incrementing grade:\n"
            << signer << std::endl;

        // Must now succeed
        signer.signForm(toSign);

        std::cout << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 12. Signing must not depend on execution grade
    title("TEST 12 - SIGNING VS EXECUTION GRADE");

    try
    {
        Bureaucrat signer("John", 15);
        Form toSign("Authorization", false, 15, 1);

        // Grade 15 is sufficient to sign despite execution requiring 1
        signer.signForm(toSign);

        std::cout << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 13. Testing beSigned directly
    title("TEST 13 - DIRECT BESIGNED EXCEPTION");

    try
    {
        Bureaucrat signer("John", 100);
        Form toSign("Bank Transfer", false, 15, 15);

        try
        {
            toSign.beSigned(signer);

            std::cout << RED << "ERROR: Expected an exception!"
                << RESET << std::endl;
        }
        catch (const Form::GradeTooLowException &e)
        {
            std::cout << e.what() << std::endl;
        }

        // Form must remain unsigned
        std::cout << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 14. Signing an already signed Form
    title("TEST 14 - FORM ALREADY SIGNED");

    try
    {
        Bureaucrat signer("John", 10);
        Form toSign("Bank Transfer", false, 15, 15);

        signer.signForm(toSign);

        std::cout << "\nAttempting to sign again...\n" << std::endl;

        // Tests your optional FormAlreadySigned exception
        signer.signForm(toSign);

        std::cout << toSign << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 15. Insertion operator with a const Form
    title("TEST 15 - CONST FORM INSERTION OPERATOR");

    try
    {
        const Form toPrint("Confidential Document", false, 20, 10);

        std::cout << toPrint << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 16. Copy constructor
    title("TEST 16 - COPY CONSTRUCTOR");

    try
    {
        Bureaucrat signer("John", 1);
        Form Original("Original", false, 15, 10);

        signer.signForm(Original);

        Form Copy(Original);

        // Both forms should have identical attributes
        std::cout << "Original:\n" << Original << std::endl;
        std::cout << "\nCopy:\n" << Copy << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 17. Copy assignment operator
    title("TEST 17 - ASSIGNMENT OPERATOR");

    try
    {
        Bureaucrat signer("John", 1);
        Form Original("Original", false, 15, 10);
        Form Assigned("Assigned", false, 100, 50);

        signer.signForm(Original);

        std::cout << "Before assignment:\n"
            << Assigned << std::endl;

        Assigned = Original;

        // Only the signed state should change
        // Name and both constant grades must remain unchanged
        std::cout << "\nAfter assignment:\n"
            << Assigned << std::endl;

        Form Unsigned("Unsigned", false, 30, 20);

        Assigned = Unsigned;

        // Signed state should return to false
        std::cout << "\nAfter assigning an unsigned Form:\n"
            << Assigned << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 18. Self-assignment
    title("TEST 18 - SELF ASSIGNMENT");

    try
    {
        Bureaucrat signer("John", 1);
        Form Assigned("Assigned", false, 15, 10);

        signer.signForm(Assigned);

        std::cout << "Before assignment:\n"
            << Assigned << std::endl;

        // Avoid Clang's direct self-assignment warning
        const Form &assRef = Assigned;
        Assigned = assRef;

        std::cout << "\nAfter assignment:\n"
            << Assigned << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 19. Assignment chaining
    title("TEST 19 - ASSIGNMENT CHAINING");

    try
    {
        Bureaucrat signer("John", 1);

        Form Original("Original", false, 15, 10);
        Form First("First", false, 30, 20);
        Form Second("Second", false, 100, 50);

        signer.signForm(Original);

        First = Second = Original;

        // All forms should be signed
        // Names and required grades must remain unchanged
        std::cout << Original << std::endl;
        std::cout << First << std::endl;
        std::cout << Second << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // 20. Stack unwinding
    title("TEST 20 - STACK UNWINDING");

    try
    {
        Bureaucrat signer("John", 15);
        Form Invalid("Invalid Form", false, 151, 15);

        std::cout << signer << std::endl;
        std::cout << Invalid << std::endl;
    }
    catch (const Form::GradeTooLowException &e)
    {
        // Bureaucrat should have been destroyed before entering catch
        std::cout << e.what() << std::endl;
    }

    // 21. Destructors
    title("TEST 21 - DESTRUCTORS");

    try
    {
        Bureaucrat Temporary("Temporary", 1);
        Form TemporaryForm("Temporary Form", false, 15, 10);

        Temporary.signForm(TemporaryForm);
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    // Form destructor should be called before Bureaucrat destructor

    title("END OF TESTS");

    return (0);
}
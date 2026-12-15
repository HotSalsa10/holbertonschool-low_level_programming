#include <stdio.h>

double add(double first, double second);
double subtract(double first, double second);
double multiply(double first, double second);
double divide(double first, double second);
void display_menu(void);

double add(double first, double second)
{
    return (first + second);
}

double subtract(double first, double second)
{
    return (first - second);
}

double multiply(double first, double second)
{
    return (first * second);
}

double divide(double first, double second)
{
    return (first / second);
}

void display_menu(void)
{
    printf("1) Add\n");
    printf("2) Subtract\n");
    printf("3) Multiply\n");
    printf("4) Divide\n");
    printf("0) Quit\n");
}

int main(void)
{
    int choice;
    double first, second, result;

    printf("Simple Calculator\n");

    while (1)
    {
        display_menu();
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice < 0 || choice > 4)
        {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        if (choice == 0)
        {
            printf("Bye!\n");
            break;
        }

        printf("Enter first number: ");
        scanf("%lf", &first);
        printf("Enter second number: ");
        scanf("%lf", &second);

        switch (choice)
        {
            case 1:
                result = add(first, second);
                break;
            case 2:
                result = subtract(first, second);
                break;
            case 3:
                result = multiply(first, second);
                break;
            case 4:
                if (second == 0)
                {
                    printf("Error: division by zero.\n");
                    continue;
                }
                result = divide(first, second);
                break;
        }

        printf("Result: %g\n", result);
    }

    return (0);
}

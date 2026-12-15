# Simple Calculator

## Compile

Run this command:

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 calculator.c -o calculator
```

## Run

```sh
./calculator
```

## Supported operations

- Addition (+)
- Subtraction (-)
- Multiplication (*)
- Division (/)
- Quit (0)

## Numeric behavior

The calculator uses double values. It supports integers and decimal numbers.
Results use a compact format.

## Known limitations

Non-numeric input is not handled. Enter numeric values when prompted.

# Minishell Naming Conventions

## Functions

-   Use `snake_case` for function names:  
    Example: `parse_command`, `execute_builtin`
-   Use the `ft_` prefix only for libft functions.

## Structs

-   Use the `t_` prefix and `snake_case`:  
    Example: `t_token`, `t_command`, `t_env_var`

## Variables

-   Use `snake_case` for local and global variables.
-   Use clear and descriptive names, avoid ambiguous abbreviations.

## Macros and Constants

-   Use uppercase letters and underscores:  
    Example: `BUFFER_SIZE`, `PROMPT`

## Files

-   Use lowercase names separated by underscores:  
    Example: `main.c`, `lexer.c`, `parser.c`, `env_utils.c`

## Other

-   Function names should clearly indicate their purpose.
-   Avoid generic names like `tmp`, `foo`, `bar` except for temporary use.
-   Builtin command names should match the bash standard.

---

## NORME (42 School Coding Standard)

At 42 School, all projects must follow the Norme, the school's coding standard.  
The main rules are:

-   The following are not allowed:  
    `for`, `do...while`, `switch`, `case`, `goto`, ternary operators (`? :`), or variable-length arrays.
-   Each function must have a maximum of 25 lines (excluding curly brackets).
-   Each line must be at most 80 columns wide, including comments.
-   A function can have a maximum of 4 named parameters.
-   No assignments and declarations on the same line (except for `static`).
-   No more than 5 variable declarations per function.
-   `.c` and `.h` files must have a header with author and date information.
-   Code must be properly indented (4-space tabs).
-   File and function names must be descriptive and in English.
-   Global variables are not allowed except in justified cases.
-   Comments must be clear and useful, avoid unnecessary comments.

---

This document must be consulted before adding new code to the project.

# Integrated Recursive-Descent Parser for a C Subset

A hand-written recursive-descent parser integrated with a lexical analyzer for validating raw C-subset source files.

## Files

| File | Purpose |
|---|---|
| `lexer.c` | Converts raw source code into tokens |
| `parser.c` | Validates the token sequence using recursive descent |

The parser includes the lexer directly:

```c
#include "lexer.c"
```

Therefore, `lexer.c` and `parser.c` must remain in the same directory.

## Supported Constructs

- `main()` program structure
- `int` and `char` declarations
- Multiple-variable declarations
- One-dimensional array declarations
- Assignment statements
- Arithmetic expressions using `+`, `-`, `*`, `/` and `%`
- Relational expressions
- `if` statements
- `if-else` statements
- Nested statement blocks

## Parser Organization

Grammar non-terminals are implemented as individual C functions, including:

- `program()`
- `declarations()`
- `data_type()`
- `identifier_list()`
- `statement_list()`
- `statement()`
- `assign_stat()`
- `expn()`
- `simple_exp()`
- `term()`
- `factor()`
- `decision_stat()`

Separating expressions into expression, term and factor functions preserves arithmetic-operator precedence.

## Error Reporting

When the received token does not match the expected grammar symbol, the parser reports:

- Expected token
- Received lexeme
- Source row
- Source column

Example format:

```text
ERROR: Expected ; Received } at row: 5, col: 1
```

## Compile

Because `parser.c` already includes `lexer.c`, compile only the parser:

```bash
gcc parser.c -o parser
```

Do not compile both source files together:

```bash
# Do not use this
gcc parser.c lexer.c -o parser
```

Compiling both may produce duplicate definitions.

## Run

```bash
./parser
```

When prompted, enter the input filename:

```text
sample_input.c
```

## Example Input

```c
main()
{
    int value;
    value = 10;

    if (value > 5)
    {
        value = value + 1;
    }
    else
    {
        value = value - 1;
    }
}
```

The exact accepted syntax depends on the restricted grammar implemented in `parser.c`.

## Integration Requirement

The lexer copy in this directory must provide the `printtoken()` function used by the parser.

If it is commented out, enable it:

```c
void printtoken(token t)
{
    if (strcmp(t.lexeme, "EOF") == 0)
        return;

    if (strcmp(t.type, "id") == 0)
        printf("id");
    else if (strcmp(t.type, "num") == 0)
        printf("num");
    else
        printf("%s", t.lexeme);
}
```

## Limitations

- Supports a restricted C grammar
- Does not construct an abstract syntax tree
- Does not maintain complete semantic type information
- Does not generate intermediate or machine code
- Is intended for educational demonstration
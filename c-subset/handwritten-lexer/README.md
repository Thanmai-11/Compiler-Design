# Hand-Written Lexer for a C Subset

A lexical analyzer implemented manually in C without using a lexer generator.

The lexer reads a source file character by character and returns one token at a time through `getnexttoken()`.

## Token Structure

Each token records:

```c
typedef struct
{
    int row;
    int col;
    char lexeme[20];
    char type[20];
} token;
```

## Recognized Input

- Keywords
- Identifiers
- Integer constants
- String literals
- Character literals
- Arithmetic operators
- Relational and assignment operators
- Parentheses, brackets and braces
- Semicolons and commas
- Preprocessor directives
- Single-line comments
- Multi-line comments
- Whitespace

## Important Functions

- `getChar()` — reads the next character and updates its position
- `retract()` — moves the input stream back by one character
- `iskeyword()` — checks whether a lexeme is a supported keyword
- `getnexttoken()` — recognizes and returns the next token
- `printtoken()` — prints a recognized token when enabled

## Use with the Parser

The integrated recursive-descent parser contains its own copy of this lexer and includes it using:

```c
#include "lexer.c"
```

The standalone file in this directory preserves the independent lexer implementation.

## Running Independently

The supplied lexer may have its demonstration `main()` function commented out. To run it independently, enable or add a driver that:

1. Opens an input source file.
2. Repeatedly calls `getnexttoken()`.
3. Prints tokens until the `EOF` token is returned.

Compile using:

```bash
gcc lexer.c -o lexer
```

Run using:

```bash
./lexer
```

## Limitations

- Recognizes only a restricted collection of C tokens
- Uses fixed-size character arrays for token text
- Does not perform parsing or semantic analysis
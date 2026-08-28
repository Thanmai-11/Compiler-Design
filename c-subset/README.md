# C-Subset Compiler Front End

This directory contains lexical analyzers and a recursive-descent parser for a restricted subset of the C programming language.

## Implementations

### Hand-Written Lexer

The hand-written lexical analyzer reads C-subset source code character by character and produces tokens containing:

- Token lexeme
- Token type
- Row number
- Column number

It recognizes keywords, identifiers, constants, literals, operators, special symbols, comments and preprocessor directives.

### Flex Lexer

The Flex specification describes C tokens using regular expressions and generates an automated scanner.

### Recursive-Descent Parser

The recursive-descent parser consumes tokens produced by the hand-written lexer and validates them against a restricted C grammar.

## Supported C Constructs

- `main()` program structure
- `int` and `char` declarations
- Multiple-variable declarations
- One-dimensional array declarations
- Assignment statements
- Arithmetic expressions
- Relational expressions
- `if` statements
- `if-else` statements
- Nested statement blocks

## Directory Structure

```text
c-subset/
├── README.md
├── flex-lexer/
│   ├── README.md
│   └── lexer.l
├── handwritten-lexer/
│   ├── README.md
│   └── lexer.c
└── recursive-descent-parser/
    ├── README.md
    ├── lexer.c
    └── parser.c
```

## Limitations

The implementation supports only a restricted educational subset of C. It is not intended to replace a standards-compliant C compiler.
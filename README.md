# Multi-Language Compiler Front Ends

Lexical analyzers and recursive-descent parsers for restricted subsets of C and PHP, developed as part of Compiler Design coursework.

The repository demonstrates hand-written lexical analysis, Flex-based scanner generation, context-free grammar design, recursive-descent parsing and source-level syntax diagnostics.

## Repository Structure

```text
.
├── c-subset/
│   ├── flex-lexer/
│   │   ├── README.md
│   │   └── lexer.l
│   ├── handwritten-lexer/
│   │   ├── README.md
│   │   └── lexer.c
│   └── recursive-descent-parser/
│       ├── README.md
│       ├── lexer.c
│       └── parser.c
└── php-subset/
    ├── README.md
    ├── grammar.txt
    ├── lexer.c
    └── parser.c
```

## C-Subset Front End

The C implementation contains:

- A hand-written lexical analyzer
- A Flex-generated lexical analyzer
- An integrated recursive-descent parser
- Recognition of declarations, arrays and assignments
- Arithmetic and relational expressions
- `if` and `if-else` statements
- Row- and column-level diagnostics

## PHP-Subset Front End

The PHP implementation contains:

- A hand-written lexical analyzer
- A context-free grammar
- An integrated recursive-descent parser
- PHP opening and closing tags
- Variables and assignment statements
- String and identifier expressions
- `echo` statements
- Row- and column-level diagnostics

## Concepts Demonstrated

- Lexical analysis
- Regular expressions
- Token generation
- Context-free grammars
- Recursive-descent parsing
- Automated scanner generation with Flex
- Operator precedence
- Syntax validation
- Error reporting

## Technologies

- C
- Flex
- GCC
- Context-Free Grammars

## Limitations

These implementations support educational subsets of C and PHP rather than their complete language specifications. Abstract syntax tree construction, semantic analysis, optimization and machine-code generation are outside the current scope.

## Author

Thanmai  
B.Tech Computer Science and Engineering (Honours)  
Manipal Institute of Technology, MAHE
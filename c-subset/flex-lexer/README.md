# Flex-Based Lexer for a C Subset

A lexical analyzer specification written using Flex and regular expressions for recognizing tokens in a restricted subset of C.

## Recognized Tokens

- Keywords: `int`, `float`, `char`, `main`, `if`, `else`
- Identifiers
- Integer constants
- String literals
- Character literals
- Arithmetic operators
- Relational operators
- Assignment operators
- Parentheses, brackets and braces
- Semicolons and commas
- Preprocessor directives
- Single-line comments
- Multi-line comments

Invalid input characters are reported by the generated lexer.

## Requirements

- Flex
- GCC

### Install Flex on macOS

```bash
brew install flex
```

Check the installation:

```bash
flex --version
```

If macOS uses its system version instead of the Homebrew version:

```bash
$(brew --prefix flex)/bin/flex --version
```

## Generate the Lexer

```bash
flex lexer.l
```

This creates:

```text
lex.yy.c
```

## Compile

```bash
gcc lex.yy.c -o lexer -lfl
```

On some macOS configurations, compile using:

```bash
gcc lex.yy.c -o lexer
```

## Run

Using a source file:

```bash
./lexer < sample_input.c
```

You can also run the lexer and enter the input directly:

```bash
./lexer
```

Press `Control-D` when finished.

## Example Input

```c
int main()
{
    int value = 10;

    if (value >= 5)
    {
        value = value + 1;
    }
}
```

## Generated Files

The generated `lex.yy.c` file and compiled executable should generally not be committed.

Add them to `.gitignore`:

```gitignore
lex.yy.c
lexer
*.o
```
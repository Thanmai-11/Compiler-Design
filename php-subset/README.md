# Lexer and Recursive-Descent Parser for a PHP Subset

A hand-written lexical analyzer and recursive-descent parser for validating a restricted subset of PHP.

Both components are implemented in C.

## Files

| File | Purpose |
|---|---|
| `grammar.txt` | Context-free grammar for the supported PHP subset |
| `lexer.c` | Converts raw PHP-subset source into tokens |
| `parser.c` | Validates the token sequence using recursive descent |

## Grammar

```text
start       -> php_open stmt_list php_close
php_open    -> <?php
php_close   -> ?>
stmt_list   -> stmt stmt_list | epsilon
stmt        -> echo_stmt | assign_stmt
echo_stmt   -> echo expr ;
assign_stmt -> var = expr ;
expr        -> string | IDENTIFIER | var
var         -> $ IDENTIFIER
string      -> "STRING_CONSTANT"
```

## Supported Constructs

- PHP opening tag: `<?php`
- PHP closing tag: `?>`
- Variables beginning with `$`
- Variable assignments
- String constants
- Identifier expressions
- Variable expressions
- `echo` statements
- Multiple consecutive statements

## Lexer

The lexer recognizes:

- `php` and `echo` keywords
- Identifiers
- PHP variable prefixes
- String constants
- Assignment operators
- Semicolons
- PHP opening and closing tag symbols
- End of file

Each token contains its name and source position.

## Parser

The recursive-descent parser implements each grammar non-terminal as a corresponding function, including:

- `start()`
- `php_open()`
- `php_close()`
- `stmt_list()`
- `stmt()`
- `echo_stmt()`
- `assign_stmt()`
- `expr()`
- `var()`
- `string()`

## Integration

The parser includes the lexer directly:

```c
#include "lexer.c"
```

Ensure that `lexer.c` and `parser.c` are in the same directory.

If the parser still contains:

```c
#include "LA.c"
```

change it to:

```c
#include "lexer.c"
```

## Compile

Compile only `parser.c` because it already includes `lexer.c`:

```bash
gcc parser.c -o php_parser
```

## Run

```bash
./php_parser
```

When prompted, enter the PHP input filename:

```text
sample_input.php
```

## Example Input

Create `sample_input.php`:

```php
<?php
$message = "Hello";
echo $message;
?>
```

A syntactically valid input produces:

```text
Accepted
```

Invalid input produces a message containing the expected token, received token, row and column.

## Limitations

- Supports only the grammar documented in `grammar.txt`
- Does not implement the complete PHP language
- Does not construct an abstract syntax tree
- Does not perform semantic analysis
- Does not execute the PHP program
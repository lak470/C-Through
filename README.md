# C-Through

*A beginner-friendly C interpreter, written in C, with its inner workings laid bare.*

C-Through is built for people learning C and for anyone curious about how interpreters work.

- **If you're learning C:** run C code without a compile step, using a slightly more lenient interpreter that warns about bad practices, gives beginner friendly error messages, and offers a step-by-step execution mode.
- **If you're curious about interpreters:** see how each stage of an interpreter is built and how the stages fit together, through an organized, readable pipeline with the design decisions explained in the docs.

## Status

Early development. The lexer is complete. The parser is in progress, the evaluator has not been started yet.

Not available yet: the step by step execution mode, the bad practice warnings, and the docs.

## What the lexer does

It reads a C source file and turns it into a list of tokens, skipping whitespace and comments. Every token carries the line and column where it started. It recognizes:

- identifiers and all 32 of the C89 keywords
- integer literals (decimal, octal, hex, with `u`, `l` and `ll` suffixes) and floating point literals (with fractions, exponents and `f`/`l` suffixes)
- character and string literals, including all the standard escape sequences (octal and hex too)
- every operator and punctuation mark, including multi-character ones like `<<=`, `->` and `...`
- `//` and `/* */` comments, which are skipped

Mistakes in the source stop the lexer with an error that names the problem, shows the offending line, and puts a caret under the exact spot.

## Building and running

You need a C compiler such as GCC.

```
gcc test_main.c -o testmain
./testmain test_content.c -l
```

On Windows, run `testmain.exe test_content.c -l` instead. The program lexes the file you give it and prints every token.

Example input:

```c
int x = 42;
```

Output:

```
TOK_INT
TOK_IDENTIFIER :- x
TOK_ASSIGN
TOK_INT_LIT :- 42
TOK_SEMICOLON
TOK_EOF
```

## Project layout

- `tokens_dir/`: the token types, the token struct, and the lexer
- `utils/`: the arena allocator, the dynamic vector, and the error and output helpers
- `test_main.c`: a small test program that you can run the lexer on and prints the tokens

## Design notes

- Token text lives in an arena allocator: one chained set of memory blocks that is freed all at once when the lexer is done, so no token is ever freed individually.
- The vector is generic (it stores any element size), and is used both for the token list and as a scratch buffer while building string literals.
- A character literal must hold exactly one character, so `'ab'`, which some compilers accept as a multi-character constant, is an error.

## Limitations

- The lexer stops at the first error it finds.
- Wide and Unicode literals (`L"..."`, `u8"..."`, `\u` escapes) are not supported.

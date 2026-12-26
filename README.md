# _printf

A reimplementation of C's `printf`, written from scratch for the ALX
low-level programming curriculum. The printing path never calls the standard
library: output goes through `write(2)` only, and every conversion is
computed by hand.

## What it supports

| Specifier | Prints |
| --- | --- |
| `%c` | one character |
| `%s` | a string |
| `%%` | a literal percent sign |
| `%d`, `%i` | signed decimal integer |
| `%u` | unsigned decimal integer |
| `%o` | unsigned octal |
| `%x`, `%X` | unsigned hexadecimal, lower and upper case |
| `%b` | unsigned binary |
| `%S` | a string, with non-printable characters as `\xHH` |
| `%p` | a pointer, as `0x` followed by lower case hex |
| `%r` | a string printed backwards |
| `%R` | a string in rot13 |

Flags `-`, `+`, space, `#` and `0` are honoured, together with a field width
and a precision, both of which also accept `*` to take the value from the
argument list. Examples:

```c
_printf("%-10s|%08.3d|%#x|%+d\n", "left", -42, 255, 7);
_printf("%*.*d\n", 8, 4, 42);
```

## Files

```
_printf.c        the format loop and the dispatch to each conversion
parse.c          reads flags, width and precision out of a specification
conversions.c    one handler per conversion character
format.c         number conversion and the shared padding code
output.c         write(2) wrappers: _putchar, _puts, put_n, put_repeat
printf.h         the only header, prototypes and the spec_t structure
examples/main.c  a short demonstration program
tests/           the test suite
```

## Build and run

The project compiles with the flags the ALX checker uses:

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c examples/main.c -o printf
```

There is also a Makefile:

```sh
make demo     # builds examples/main.c into ./demo
make test     # builds and runs the test suite
make clean
```

## Tests

```sh
./tests/run_tests.sh
```

The suite runs 511 checks and prints a pass or fail line for each mismatch.
For `%d`, `%i`, `%u`, `%o`, `%x`, `%X`, `%c`, `%s`, `%p` and `%%` it compares
the output and the return value against the C library's own `snprintf`, over
a table of values that includes `INT_MIN`, `INT_MAX` and `UINT_MAX`. The
conversions that the C library does not have, `%b`, `%S`, `%r` and `%R`, are
checked against hand written expected strings.

To capture the output, the tests point file descriptor 1 at a temporary file,
call `_printf`, and read the file back.

## Behaviour worth knowing

- `_printf` returns the number of characters printed, or `-1` when the format
  string is `NULL`, ends in the middle of a specification (`"abc%"`), or uses
  a length modifier.
- `%p` with a `NULL` pointer prints `(nil)`, as glibc does.
- `%s` with a `NULL` pointer prints `(null)`.
- Precision on an integer sets the minimum number of digits, and a precision
  of `0` with the value `0` prints nothing, both matching C.

## Limitations

- No length modifiers. `%ld`, `%hd` and friends are rejected with `-1` rather
  than printing the wrong value.
- No floating point conversions, no `%n`.
- Only the standard output stream, file descriptor 1.

## License

MIT, see [LICENSE](LICENSE).

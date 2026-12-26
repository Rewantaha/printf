#!/bin/sh
# Builds the library with the project's warning flags and runs the test suite.
set -e

CC=${CC:-gcc}
CFLAGS="-Wall -Werror -Wextra -pedantic -std=gnu89"
cd "$(dirname "$0")/.."

echo "compiling with: $CC $CFLAGS"
$CC $CFLAGS -c _printf.c output.c parse.c format.c conversions.c
$CC $CFLAGS tests/test_printf.c \
	_printf.o output.o parse.o format.o conversions.o \
	-o tests/test_printf
echo "running tests"
./tests/test_printf
status=$?
rm -f ./*.o tests/test_printf
exit $status

CC = cc
CFLAGS = -Wall -Wextra -std=c11 -Isrc

SRC = \
  src/dodo.c \
  src/dodo_markup.c \
  src/dodoc_lexer.c \
  src/dodoc_parser.c \
  src/dodoc_checker.c \
  src/dodoc_runtime.c \
  src/dodo_analyze.c \
  src/dodo_exec.c \
  src/main.c

dodo: $(SRC)
	$(CC) $(CFLAGS) -o dodo $(SRC)

clean:
	rm -f dodo

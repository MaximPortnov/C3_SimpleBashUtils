CC=gcc
CFLAGS=-Wall -Werror -Wextra -std=c11
SOURCES := $(shell find -name "*.c")
OBJECTS := $(SOURCES:.c=.o)
EXECUTABLE=s21_cat
PATHBUILD=./

all: $(EXECUTABLE)

$(EXECUTABLE): $(SOURCES) $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o ${PATHBUILD}$(EXECUTABLE)

.c.o:
	$(CC) -c $(CFLAGS) $< -o $@

clean: cleano cleane
	
cleano:
	rm -f $(OBJECTS);

cleane:
	rm -f $(EXECUTABLE)

rebuild: clean all

style:
	find -name "*.[ch]" -exec clang-format -i {} \;

check:
	find -name "*.[ch]" -exec cppcheck {} \;

valgrind:
	make all CFLAGS="$(CFLAGS) -g"

before_push: clean style check
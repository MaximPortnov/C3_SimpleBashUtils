CC=gcc
CFLAGS=-Wall -Werror -Wextra -std=c11
SOURCES := $(shell find -name "*.c")
OBJECTS := $(SOURCES:.c=.o)
EXECUTABLE=s21_grep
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
	find -name "*.[ch]" -exec clang-format -n {} \;

check:
	find -name "*.[ch]" -exec cppcheck -n {} \;

test: 
	$(CC) -g -Wextra $(SOURCES) -o ${PATHBUILD}$(EXECUTABLE)
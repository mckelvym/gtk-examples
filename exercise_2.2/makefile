CC=g++
CPPPLAGS+=-Wall -Werror -g
CPPFLAGS+=-I/usr/include $(shell pkg-config --cflags gtk+-2.0) \
	-L/usr/lib $(shell pkg-config --libs gtk+-2.0)
LDFLAGS=
PROGS=example

SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

example : $(OBJECTS)
	$(CC) -o $@ $(OBJECTS) $(CPPFLAGS) $(LDFLAGS)

clean:
	rm -f $(PROGS) $(OBJECTS) *~

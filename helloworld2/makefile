CC=g++
CPPPLAGS+=-Wall -g
CPPFLAGS+=-I/usr/include $(shell pkg-config --cflags gtk+-2.0) \
	-L/usr/lib $(shell pkg-config --libs gtk+-2.0)
LDFLAGS=
PROGS=hello_world

SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

hello_world : $(OBJECTS)
	$(CC) -o $@ $(OBJECTS) $(CPPFLAGS) $(LDFLAGS)

clean:
	rm -f $(PROGS) $(OBJECTS) *~

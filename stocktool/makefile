PROG=stocktool
####################

CC=g++
CPPPLAGS+=-Wall -Werror -g
CPPFLAGS+=-I/usr/include
CPPFLAGS+=-L/usr/lib
CPPFLAGS+=-I/usr/include/gtk-2.0/gdk/
CPPFLAGS+=$(shell pkg-config --cflags libglade-2.0 gthread-2.0)
LDFLAGS	+=$(shell pkg-config --libs libglade-2.0 gthread-2.0) -rdynamic
#-rdynamic fixes signal handlers not being connected
SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

default: all

all:	$(PROG)
$(PROG):$(OBJECTS)
	$(CC) $(LDFLAGS) -o $(PROG) $(OBJECTS)
clean:
	rm -f $(PROG) $(OBJECTS) *~
%.o:	%.C
	$(CC) $(CPPFLAGS) -o $@ -c $<

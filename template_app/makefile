CC=g++
CPPFLAGS+=	$(shell pkg-config --cflags libglade-2.0 gthread-2.0)
CPPFLAGS+=	-I/usr/include -I/usr/include/gtk-2.0/gdk/
LDLIBS +=	$(shell pkg-config --libs libglade-2.0 gthread-2.0) -rdynamic
#-rdynamic fixes signal handlers not being connected
PROG=my_prog
SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

$(PROG) : $(OBJECTS)
	$(CC) -o $@ $(OBJECTS) $(CPPFLAGS) $(LDLIBS)
clean:
	rm -f $(PROG) $(OBJECTS) *~


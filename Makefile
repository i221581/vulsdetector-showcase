all: showcase

showcase: src/main.c src/greet.c src/banner.c src/logger.c src/config.c src/motd.c src/notes.c src/state.c src/status.c src/session.c include/state.h
	cc -Wall -o showcase src/*.c

shape.o: src/shape.cpp
	c++ -c src/shape.cpp -o shape.o

clean:
	rm -f showcase *.o

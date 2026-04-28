CPPFLAGS=-std=gnu++98 -pedantic -Wall -Werror -ggdb3
PROGRAM=test2

$(PROGRAM): $(PROGRAM).cpp poly.hpp 
	g++ $(CPPFLAGS) -o $(PROGRAM) $(PROGRAM).cpp

.PHONY: clean
clean:
	rm -f *.o *~ $(PROGRAM)
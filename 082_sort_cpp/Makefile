CPPFLAGS=-std=gnu++11 -pedantic -Wall -Werror -ggdb3
PROGRAM=sortLines
$(PROGRAM): $(PROGRAM).o
	g++ -o $@ $(PROGRAM).o
$(PROGRAM).o: $(PROGRAM).cpp
	g++ $(CPPFLAGS) -c $(PROGRAM).cpp
.PHONY: clean
clean:
	rm -f *.o *~ $(PROGRAM)
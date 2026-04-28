CPPFLAGS=-std=gnu++98 -pedantic -Wall -Werror -ggdb3
SRCS=$(wildcard *.cpp)
OBJS=$(patsubst %.cpp, %.o, $(SRCS))
PROGRAM=circles
$(PROGRAM): $(OBJS)
	g++ $(CPPFLAGS) -o $@ $(OBJS)
%.o: %.cpp %.hpp
	g++ -c $(CPPFLAGS) $<
clean:
	rm -f $(OBJS) $(PROGRAM) *~
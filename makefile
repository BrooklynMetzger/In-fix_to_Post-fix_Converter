#Brooklyn Metzger

in2post: in2post.o stack.h
	g++ -o in2post.x in2post.o stack.h

in2post.o: in2post.cpp stack.h stack.hpp
	g++ -c in2post.cpp

clean:
	rm *.o

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

OBJS = main.o ComplexPlane.o

all: mandelbrot_demo

mandelbrot_demo: $(OBJS)
	$(CXX) $(CXXFLAGS) -o mandelbrot_demo $(OBJS) $(SFML_LIBS)

main.o: main.cpp ComplexPlane.h
	$(CXX) $(CXXFLAGS) -c main.cpp

ComplexPlane.o: ComplexPlane.cpp ComplexPlane.h
	$(CXX) $(CXXFLAGS) -c ComplexPlane.cpp

clean:
	rm -f *.o mandelbrot_demo

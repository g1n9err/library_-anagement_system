CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = library_app

OBJS = main.o Publication.o Publications.o Library.o ConsoleUI.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.cpp ConsoleUI.hpp Library.hpp PublicationFactory.hpp Publications.hpp
Publication.o: Publication.cpp Publication.hpp LibraryExceptions.hpp
Publications.o: Publications.cpp Publications.hpp Publication.hpp PublicationFactory.hpp
Library.o: Library.cpp Library.hpp Publication.hpp SearchStrategies.hpp LibraryExceptions.hpp
ConsoleUI.o: ConsoleUI.cpp ConsoleUI.hpp Library.hpp SearchStrategies.hpp LibraryExceptions.hpp

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET)

.PHONY: all run clean

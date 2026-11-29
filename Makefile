# compile program 
CXX = g++
#compile flags and runtime libarary compatiability
CXXFLAGS = -std=c++17 -pthread -static-libstdc++ -static-libgcc

#default target builds executable
TARGET: pipegrep

#soruce files
SOURCES= main.cpp args.cpp stage1.cpp stage2.cpp stage3.cpp stage4.cpp stage5.cpp

#header files
HEADERS =pipeline.h bounded_buffer.h

#default target

all: $(TARGET)

#compile program
$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

#remove compiled executale
clean:
	rm -f $(TARGET) *.o
#dont represent actual files
.PHONY: all clean
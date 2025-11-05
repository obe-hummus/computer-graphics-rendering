# set compilers
CXX ?= clang++
CC ?= clang

# compiler flags
CXXFLAGS = -std=c++17 -Wall

# target executable
TARGET = app

# source files
SRCS := $(wildcard *.cpp)

# object files
OBJS = $(SRCS:.cpp=.o)

# default rule
all: $(TARGET)

# link object files into executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

# compile .cpp files into .o files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# clean up object files and executable
clean:
	rm -f $(OBJS) $(TARGET)
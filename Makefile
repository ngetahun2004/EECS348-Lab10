CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = lab10
SRC = Basic_Calculator.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

clean:
	rm -f $(OBJ) $(TARGET)



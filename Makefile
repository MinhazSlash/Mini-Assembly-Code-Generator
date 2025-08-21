CXX = g++
CXXFLAGS = -std=c++17 -Wall
SRC_DIR = src
OBJ = $(SRC_DIR)/main.o $(SRC_DIR)/ExpressionCompiler.o
TARGET = asmgen

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
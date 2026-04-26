# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Ih

# Project files
SRC = src/main.cpp src/TableSchema.cpp src/FactTable.cpp src/LSMTree.cpp src/SQLParser.cpp src/DatabaseManager.cpp \
      src/testBenches/FactTable_tb.cpp \
      src/testBenches/LSMTree_tb.cpp \
      src/testBenches/TableSchema_tb.cpp \
	  src/testBenches/complexSearch_tb.cpp \
	  src/testBenches/aggregate_tb.cpp \
	  src/testBenches/SQLParser_tb.cpp \
	  src/testBenches/DatabaseManager_tb.cpp \
	  src/testBenches/DatabaseManagerWithFiles_tb.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = app

# Default rule
all: $(TARGET)

# Build target
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

# Compile .cpp into .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run program
run: $(TARGET)
	./$(TARGET)

# Clean build files
clean:
	rm -f $(OBJ) $(TARGET)

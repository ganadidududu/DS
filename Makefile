CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Werror

# Targets
Q1_TARGET = Question1_HashTable
Q2_TARGET = BinaryTreeTraversals
Q3_TARGET = Question3_Trie

# Source files
Q1_SRC = Question1_HashTable.cpp
Q2_SRC = BinaryTreeTraversals.cpp
Q3_SRC = Question3_Trie.cpp

# Build all programs
all: $(Q1_TARGET) $(Q2_TARGET) $(Q3_TARGET)

# Question 1: Hash Table
$(Q1_TARGET): $(Q1_SRC)
	$(CXX) $(CXXFLAGS) -o $(Q1_TARGET) $(Q1_SRC)

# Question 2: Binary Tree Traversals
$(Q2_TARGET): $(Q2_SRC)
	$(CXX) $(CXXFLAGS) -o $(Q2_TARGET) $(Q2_SRC)

# Question 3: Trie Data Structure
$(Q3_TARGET): $(Q3_SRC)
	$(CXX) $(CXXFLAGS) -o $(Q3_TARGET) $(Q3_SRC)

# Clean all binaries
clean:
	rm -f $(Q1_TARGET) $(Q2_TARGET) $(Q3_TARGET)

# Run individual questions
run-q1: $(Q1_TARGET)
	@echo "=== Running Question 1: Hash Table ==="
	./$(Q1_TARGET)

run-q2: $(Q2_TARGET)
	@echo "=== Running Question 2: Binary Tree Traversals ==="
	./$(Q2_TARGET)

run-q3: $(Q3_TARGET)
	@echo "=== Running Question 3: Trie Data Structure ==="
	./$(Q3_TARGET)

# Run all questions
run-all: all
	@echo ""
	@echo "========================================="
	@echo "   Running All Lab 4 Questions"
	@echo "========================================="
	@echo ""
	@make run-q1
	@echo ""
	@echo "========================================="
	@echo ""
	@make run-q2
	@echo ""
	@echo "========================================="
	@echo ""
	@make run-q3
	@echo ""
	@echo "========================================="
	@echo "   All questions completed successfully!"
	@echo "========================================="

# Test compilation (build all with warnings as errors)
test: clean all
	@echo "All programs compiled successfully with no warnings!"

.PHONY: all clean run-q1 run-q2 run-q3 run-all test

# Same targets as ~/.local/share/templates/Makefile.cpp, but the sources live
# in BoxingChampionship/ (the Visual Studio project folder), not the repo root.
# Don't copy the template over this file: it only looks for *.cpp in the root.
#
#   make          build ./main
#   make run      build and play
#   make debug    build ./main-debug with address + undefined sanitizers, and run it
#   make test     build and run tests/CombatTest.cpp
#   make clean    delete everything that was built

CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g
SANITIZE := -fsanitize=address,undefined -fno-omit-frame-pointer

SRC_DIR := BoxingChampionship
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(SOURCES:$(SRC_DIR)/%.cpp=build/%.o)

.PHONY: all run debug test clean

all: main

main: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: main
	./main

main-debug: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SANITIZE) $(SOURCES) -o $@

debug: main-debug
	./main-debug

combat-test: tests/CombatTest.cpp $(SRC_DIR)/Attack.cpp $(SRC_DIR)/Block.cpp $(SRC_DIR)/Fighter.cpp $(SRC_DIR)/PlayerFighter.cpp $(SRC_DIR)/Utils.cpp
	$(CXX) $(CXXFLAGS) -I $(SRC_DIR) $^ -o $@

test: combat-test
	./combat-test

clean:
	rm -rf build main main-debug combat-test

-include $(OBJECTS:.o=.d)

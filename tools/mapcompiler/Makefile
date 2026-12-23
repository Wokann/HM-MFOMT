CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra
ifeq ($(OS),Windows_NT)
EXE := .exe
endif

mapcompiler$(EXE): mapcompiler.cpp nlohmann/json.hpp Makefile
	$(CXX) $(CXXFLAGS) $< -o $@

.PHONY: clean
clean:
	$(RM) mapcompiler mapcompiler.exe

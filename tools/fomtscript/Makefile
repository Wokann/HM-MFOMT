CXX ?= g++
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic

SRCS := $(filter-out src/check.cc,$(wildcard src/*.cc))
HEADERS := $(wildcard src/*.hh) include/script_opcodes.h
CORE_SRCS := $(filter-out src/main.cc,$(SRCS))

ifeq ($(OS),Windows_NT)
EXE := .exe
LDLIBS += -lshell32
LDFLAGS += -static
else
EXE :=
endif

.PHONY: all check clean

all: fomtscript$(EXE)

fomtscript$(EXE): $(SRCS) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $(SRCS) -o $@ $(LDFLAGS) $(LDLIBS)

fomtscript-check$(EXE): src/check.cc $(CORE_SRCS) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 src/check.cc $(CORE_SRCS) -o $@ $(LDFLAGS) $(LDLIBS)

check: fomtscript$(EXE) fomtscript-check$(EXE)
	./fomtscript$(EXE) --help
	./fomtscript-check$(EXE)

clean:
	$(RM) fomtscript fomtscript.exe fomtscript-check fomtscript-check.exe

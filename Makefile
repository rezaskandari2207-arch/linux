CXX := g++
CPPFLAGS := -Iinclude
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /C
EXT := .exe
RUN :=
else
EXT :=
RUN := ./
endif

APP := linux.sim$(EXT)
TEST := regression-tests$(EXT)
COMMON := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
HEADERS := $(wildcard include/*.hpp)

.PHONY: all run test clean rebuild
all: $(APP)

$(APP): src/main.cpp $(COMMON) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

$(TEST): tests/Regression.cpp $(COMMON) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

run: $(APP)
	$(RUN)$(APP)

test: $(TEST)
	$(RUN)$(TEST)

clean:
ifeq ($(OS),Windows_NT)
	if exist $(APP) del /Q $(APP)
	if exist $(TEST) del /Q $(TEST)
else
	rm -f $(APP) $(TEST)
endif

rebuild: clean
	$(MAKE) all

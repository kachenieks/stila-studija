CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET   = app.exe
SRC      = main.cpp

.PHONY: all run test clean rebuild help

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	.\$(TARGET)

test: $(TARGET)
	@echo --- Running automated tests ---
	@echo Test 1: iziet uzreiz
	echo 0 | .\$(TARGET)
	@echo Test 2: katalogs un rekordi
	(echo 2 & echo 3 & echo 0) | .\$(TARGET)

clean:
	if exist $(TARGET) del /f /q $(TARGET)

rebuild: clean all

help:
	@echo Available commands:
	@echo   make          - Compile $(SRC) into $(TARGET)
	@echo   make run      - Build (if needed) and run
	@echo   make test     - Run automated tests
	@echo   make clean    - Delete compiled binary
	@echo   make rebuild  - Clean and compile from scratch

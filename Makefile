CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET = app.exe
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	.\$(TARGET)

clean:
	if exist $(TARGET) del /f /q $(TARGET)
CXX = g++
CXXFLAGS = -std=c++11
SOURCES = main.cpp $(wildcard CS3113/*.cpp)
HEADERS = $(wildcard CS3113/*.h)
TARGET = raylib_app
RAYLIB = $(shell pkg-config --cflags --libs raylib 2>/dev/null)

ifeq ($(OS),Windows_NT)
  TARGET = raylib_app.exe
  ifeq ($(strip $(RAYLIB)),)
    RAYLIB = -IC:/raylib/include -LC:/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm
  endif
endif

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@ $(RAYLIB)

.PHONY: run clean
run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
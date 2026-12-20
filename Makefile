CXX ?= g++
CXXFLAGS ?= -std=c++17

TARGET := pattern_photo
SOURCES := src/main.cpp src/image.cpp src/ssd.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -f $(TARGET)

CXX ?= g++
CXXFLAGS ?= -std=c++17

TARGET := pattern_photo
OPENMP_TARGET := pattern_photo_omp
SOURCES := src/main.cpp src/image.cpp src/ssd.cpp

.PHONY: all openmp clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

openmp: $(OPENMP_TARGET)

$(OPENMP_TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -fopenmp $(SOURCES) -o $@

clean:
	rm -f $(TARGET) $(OPENMP_TARGET)

CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

SRCS := main.cpp \
        Model/RubiksCube.cpp \
        PatternDatabases/NibbleArray.cpp \
        PatternDatabases/math.cpp \
        PatternDatabases/PatternDatabase.cpp \
        PatternDatabases/CornerPatternDatabase.cpp \
        PatternDatabases/CornerDBMaker.cpp

TARGET := rubiks_cube_solver

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) $(TARGET).exe

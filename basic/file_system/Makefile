CXX = g++
CXXFLAGS = -Wall -std=c++11
OBJS = main.o fs.o
TARGET = test_fs

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp fs.h
	$(CXX) $(CXXFLAGS) -c main.cpp

fs.o: fs.cpp fs.h
	$(CXX) $(CXXFLAGS) -c fs.cpp

clean:
	rm -f *.o $(TARGET)

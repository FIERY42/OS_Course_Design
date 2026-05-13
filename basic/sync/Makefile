CXX = g++
# 必须加上 -pthread 标记才能使用多线程和POSIX信号量
CXXFLAGS = -Wall -std=c++11 -pthread
TARGET = test_sync
SRCS = main.cpp producer_consumer.cpp reader_writer.cpp dining_philosophers.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

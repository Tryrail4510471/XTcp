CXX      = g++
CXXFLAGS = -std=c++11 -Wall -g -pthread
LDFLAGS  = -pthread

all: TcpServer TcpClient

TcpServer: ./server/main.cpp XTcp.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

TcpClient: ./client/main.cpp XTcp.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f TcpServer TcpClient

.PHONY: all clean
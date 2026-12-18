CXX      = g++
CXXFLAGS = -std=c++11 -Wall -g -pthread
LDFLAGS  = -pthread

all: xhttp TcpClient

xhttp: ./server.cpp ../XTcp.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

TcpClient: ./client.cpp ../XTcp.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f xhttp TcpClient

.PHONY: all clean
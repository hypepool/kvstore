CXX = g++
CXXFLAGS = -std=c++14 -Wall -O2 -D_WIN32_WINNT=0x0600
LIBS = -lws2_32

SRC = src/store.cpp src/handler.cpp
SERVER_SRC = src/server.cpp
CLIENT_SRC = src/client.cpp

all: server.exe client.exe

server.exe: $(SERVER_SRC) $(SRC)
	$(CXX) $(CXXFLAGS) -o server.exe $(SERVER_SRC) $(SRC) $(LIBS)

client.exe: $(CLIENT_SRC)
	$(CXX) $(CXXFLAGS) -o client.exe $(CLIENT_SRC) $(LIBS)

clean:
	del /Q *.exe 2>nul || true

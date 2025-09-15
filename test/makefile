
CFLAG= -std=c++11 -I ../../build/release-install-cpp11/include/
LFLAG= -L ../../build/release-install-cpp11/lib -lmuduo_net -lmuduo_base -pthread -L/usr/local/lib -ljsoncpp
.PHONY:all
all:server client
server:test_server.cpp
	g++ -g $(CFLAG) $^ -o$@ $(LFLAG)
client:test_client.cpp
	g++ $(CFLAG) $^ -o$@ $(LFLAG)




# test:test.cc
# 	g++ -std=c++11 $^ -o $@ -L/usr/local/lib -ljsoncpp
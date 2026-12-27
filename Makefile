CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

all: dyrektor klient

dyrektor: dyrektor.cpp utils.cpp common.h utils.h
	$(CXX) $(CXXFLAGS) dyrektor.cpp utils.cpp -o $@

klient: klient.cpp utils.cpp common.h utils.h
	$(CXX) $(CXXFLAGS) klient.cpp utils.cpp -o $@

clean:
	rm -f dyrektor klient raport.txt

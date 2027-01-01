CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

all: dyrektor klient pracownik

dyrektor: dyrektor.cpp utils.cpp common.h utils.h
	$(CXX) $(CXXFLAGS) dyrektor.cpp utils.cpp -o $@

klient: klient.cpp utils.cpp common.h utils.h
	$(CXX) $(CXXFLAGS) klient.cpp utils.cpp -o $@

pracownik: pracownik.cpp utils.cpp common.h utils.h
	$(CXX) $(CXXFLAGS) pracownik.cpp utils.cpp -o $@

clean:
	rm -f dyrektor klient pracownik raport.txt

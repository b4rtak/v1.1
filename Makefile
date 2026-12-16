CXX = g++
OPT = -O2
CXXFLAGS = $(OPT) -std=c++17

programa: main.cpp studentas.cpp failai.cpp studentas.h failai.h zmogus.h
	$(CXX) $(CXXFLAGS) main.cpp studentas.cpp failai.cpp -o programa

clean:
	rm -f programa vargsiukai.txt kietiakiai.txt rezultatai.txt

DOXYGEN = /Applications/Doxygen.app/Contents/Resources/doxygen

doc:
	$(DOXYGEN) Doxyfile

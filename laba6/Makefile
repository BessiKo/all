CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LIBS = -lpqxx -lpq

TARGET = gummi_app
SRCS = main.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIBS)

clean:
	rm -f $(TARGET)

.PHONY: clean
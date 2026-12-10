CXX      = g++
CXXFLAGS = -Wall -O2 -std=c++17
LIBS     = -lcryptopp
TARGET   = cipher_app
SRCS     = main.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS) $(LIBS)

clean:
	rm -f $(TARGET)

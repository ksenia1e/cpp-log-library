CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -fPIC
LDFLAGS = -pthread

LIB_NAME = libloglibrary.so
LIB_SRCS = LogLibrary.cpp
LIB_OBJS = $(LIB_SRCS:.cpp=.o)

APP_NAME = client
APP_SRCS = LogClient.cpp
APP_OBJS = $(APP_SRCS:.cpp=.o)

all: $(LIB_NAME) $(APP_NAME)

$(LIB_NAME): $(LIB_OBJS)
	$(CXX) -shared -o $@ $^

$(APP_NAME): $(APP_OBJS) $(LIB_NAME)
	$(CXX) -o $@ $^ $(LDFLAGS) -L. -lloglibrary

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(LIB_NAME) $(APP_NAME)
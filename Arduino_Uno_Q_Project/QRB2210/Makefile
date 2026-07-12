CXX = g++
CXXFLAGS = -Wall -Wextra -O2 -std=c++17 -I.
LIBS = -lpaho-mqtt3cs -lcjson -lssl -lcrypto -lpthread

SRCS = main.cpp rpc_client.cpp mqtt_client.cpp json_serializer.cpp network_manager.cpp command_handler.cpp logger.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = uno_q_telemetry

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

CC = gcc
CFLAGS = -Wall -Wextra -O2 -I.
LIBS = -lpaho-mqtt3cs -lcjson -lssl -lcrypto

SRCS = main.c mqtt_client.c json_serializer.c network_manager.c
OBJS = $(SRCS:.c=.o)
TARGET = uno_q_telemetry

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

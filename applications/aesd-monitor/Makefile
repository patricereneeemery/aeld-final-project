CC ?= gcc

CFLAGS += -Wall -Wextra -Werror -g -pthread

LDFLAGS ?=

TARGET=aesd-monitor

SRCS=src/main.c \
     src/server.c \
     src/monitor.c \
     src/gpio.c \
     src/logger.c \
     src/alerts.c \
     src/monitor_thread.c \
     src/network.c \
     src/rest_api.c \
     src/database.c \
     src/config.c

OBJS=$(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -pthread -o $@ $^ -lsqlite3

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean

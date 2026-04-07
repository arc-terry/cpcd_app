CC      = gcc
TARGET  = cpcd_app
SRC     = cpcd_app.c
CFLAGS += -Wall -Wextra $(shell pkg-config --cflags libcpc)
LDLIBS += $(shell pkg-config --libs libcpc)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC) cpc_commands.h
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(TARGET)

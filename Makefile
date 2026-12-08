CC = gcc
CFLAGS = -c -Wall
SOURCES = Server.c Client.c
OBJECTS = $(SOURCES:.c=.o)
EXECUTABLE = $(SOURCES:.c=)

all: $(EXECUTABLE)

# Pull in dependency info for existing .o files
-include $(OBJECTS:.o=.d)

# Build each executable from its own matching .o file ($@ matches target name)
$(EXECUTABLE): %: %.o
	$(CC) $< $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLE) *.d

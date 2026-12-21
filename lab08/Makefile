CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
INCLUDES = -Iinclude

TARGET = build/solar_station.exe
OBJECTS = build/main.o build/inverter.o build/storage.o build/analysis.o

all: $(TARGET)

build:
	mkdir build

build/main.o: src/main.c include/inverter.h include/storage.h include/analysis.h | build
	$(CC) $(CFLAGS) $(INCLUDES) -c src/main.c -o build/main.o

build/inverter.o: src/inverter.c include/inverter.h | build
	$(CC) $(CFLAGS) $(INCLUDES) -c src/inverter.c -o build/inverter.o

build/storage.o: src/storage.c include/storage.h include/inverter.h | build
	$(CC) $(CFLAGS) $(INCLUDES) -c src/storage.c -o build/storage.o

build/analysis.o: src/analysis.c include/analysis.h include/config.h include/inverter.h | build
	$(CC) $(CFLAGS) $(INCLUDES) -c src/analysis.c -o build/analysis.o

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

release: all

debug: | build
	$(CC) -std=c11 -Wall -Wextra -Wpedantic -g -O0 $(INCLUDES) src/main.c src/inverter.c src/storage.c src/analysis.c -o build/solar_debug.exe

custom: | build
	$(CC) -std=c11 -Wall -Wextra -Wpedantic -O2 -DMIN_EFFICIENCY=90 $(INCLUDES) src/main.c src/inverter.c src/storage.c src/analysis.c -o build/solar_custom.exe

clean:
	rm -f build/*.o
	rm -f build/*.exe

.PHONY: all release debug custom clean


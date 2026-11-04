CC = gcc
CFLAGS = -Wall -g
LIBS = -lGL -lglut -lGLU -lm

TARGET = tre
OBJS = main.o vertex.o transformations.o tessellation.o clipping.o

#Default Rule
all:$(TARGET)

#link object files into tree
$(TARGET): $(OBJS)
	$(CC) $(CGLAGS) -o $(TARGET) $(OBJS) $(LIBS)

#compile main.c
main.o: main.c vertex.c transformations.c tessellation.c
	$(CC) $(CFLAGS) -c main.c

#Compile vertex.c
vertex.o: vertex.c vertex.h
	$(CC) $(CFLAGS) -c vertex.c

#Compile transformations.c
transformations.o: transformations.c transformations.h
	$(CC) $(CFLAGS) -c transformations.c

#Compile tessellation.c
tessellation.o: tessellation.c tessellation.h
	$(CC) $(CFLAGS) -c tessellation.c

#Compile Clipping.c
clipping.o: clipping.c clipping.h
	$(CC) $(CFLAGS) -c clipping.c

#Clean up
clean:
	rm -f $(OBJS) $(TARGET) tre

.PHONY: all clean

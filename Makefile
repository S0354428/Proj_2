CC = gcc
CFLAGS = -Wall -g
LIBS = -lGL -lglut -lGLU -lm

TARGET = tre
OBJS = main.o vertex.o transformations.o

#Default Rule
all:$(TARGET)

#link object files into tree
$(TARGET): $(OBJS)
	$(CC) $(CGLAGS) -o $(TARGET) $(OBJS) $(LIBS)

#compile main.c
main.o: main.c vertex.c
	$(CC) $(CFLAGS) -c main.c

#Compile vertex.c
vertex.o: vertex.c vertex.h
	$(CC) $(CFLAGS) -c vertex.c

#Compile transformations.c
transformations.o: transformations.c transformations.h
	$(CC) $(CFLAGS) -c transformations.c

#Clean up
clean:
	rm -f $(OBJS) $(TARGET) tre

.PHONY: all clean

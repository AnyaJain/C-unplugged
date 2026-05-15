CC = gcc
CFLAGS = -Wall -Wextra -g

OBJ = main.o song.o playlist.o queue.o memory.o

unplugged: $(OBJ)
	$(CC) $(CFLAGS) -o unplugged $(OBJ)

main.o: main.c song.h playlist.h queue.h memory.h
song.o: song.c song.h
playlist.o: playlist.c playlist.h song.h
queue.o: queue.c queue.h song.h playlist.h
memory.o: memory.c memory.h song.h playlist.h queue.h

clean:
	rm -f *.o unplugged

run: unplugged
	./unplugged

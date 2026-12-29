CC := gcc

main : main.o array.o linkedList.o matrix.o graph.o
	$(CC) -o main main.o array.o linkedList.o matrix.o graph.o


main.o: main.c
	$(CC) -c main.c -o main.o

array.o: array.c
	$(CC) -c array.c -o array.o

matrix.o: matrix.c
	$(CC) -c matrix.c -o matrix.o

graph.o: graph.c
	$(CC) -c graph.c -o graph.o

linkedlist.o: linkedlist.c
	$(CC) -c linkedlist.c -o linkedlist.o


clean:
	rm -f *.o main
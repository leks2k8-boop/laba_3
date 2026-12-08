laba_3: main.o stack.o sort.o
	gcc main.o stack.o sort.o -o laba_3

main.o: main.c
	gcc -c main.c

stack.o: stack.c
	gcc -c stack.c

sort.o: sort.c
	gcc -c sort.c

clean:
	del /Q *.o *.exe

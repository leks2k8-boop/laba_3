CFLAGS = -O3

laba_3: main.o stack.o sort.o other_func.o
	gcc main.o stack.o sort.o other_func.o -o laba_3

main.o: main.c stack.h sort.h other_func.h
	gcc -c main.c

stack.o: stack.c stack.h
	gcc -c stack.c

sort.o: sort.c sort.h stack.h
	gcc -c sort.c

other_func.o: other_func.c other_func.h stack.h sort.h
	gcc -c other_func.c

clean:
	del *.o laba_3.exe
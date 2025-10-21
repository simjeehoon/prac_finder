prac_finder: path_queue.o file_data.o prompt.o find.o compare.o
	gcc -o prac_finder path_queue.o file_data.o find.o prompt.o compare.o main.c

file_data.o: file_data.c file_data.h
	gcc -c -o file_data.o file_data.c

path_queue.o: path_queue.c path_queue.h
	gcc -c -o path_queue.o path_queue.c

find.o: find.c find.h
	gcc -c -o find.o find.c

prompt.o: prompt.c prompt.h
	gcc -c -o prompt.o prompt.c

compare.o: compare.c compare.h
	gcc -c -o compare.o compare.c

clean:
	rm *.o prac_finder




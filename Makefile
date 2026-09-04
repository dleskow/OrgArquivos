all:
	gcc -o storage src/main.c src/file_io.c
run:
	./storage

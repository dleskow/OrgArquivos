all:
	gcc -o storage src/main.c src/file_io.c src/file_search.c src/fornecidas.c
run:
	./storage
zip:
	zip orgArq.zip Makefile conectaPoPs.csv -r src/

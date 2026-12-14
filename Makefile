all:
	gcc -o storage src/main.c src/conectaPops/*.c src/pops/*.c src/analisaPops/*.c src/fornecidas.c
	cp storage bin/storage
run:
	./storage
zip:
	zip orgArq.zip Makefile *.csv video_apresentacao*.txt -r src/
testcase:
	gcc -o bin/gen_conn_case bin/testcases/gen_conn_case.c
	cd bin && ./gen_conn_case

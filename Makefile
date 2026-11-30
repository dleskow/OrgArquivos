all:
	gcc -o storage src/main.c src/conectaPops/*.c src/pops/*.c src/analisaPops/*.c src/fornecidas.c
run:
	./storage
zip:
	zip orgArq.zip Makefile *.csv video_apresentacao*.txt -r src/
testcase:
	gcc -o gen_test gen_test.c
	./gen_test

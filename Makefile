build: main

main: *.c
	clang *.c -g -o main

clean:
	rm -f main
all: main.o GrafoPonderado.o
	@gcc main.o GrafoPonderado.o -o exe
	@rm -r main.o GrafoPonderado.o
main.o: main.c
	@gcc main.c -c -Wall
GrafoPonderado.o: GrafoPonderado.c
	@gcc GrafoPonderado.c -c -Wall
run:
	@./exe

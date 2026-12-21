programa: main.c interfaz.c funciones.c interfaz.h funciones.h
	gcc -Wall -Wextra -o programa main.c interfaz.c funciones.c $$(pkg-config --cflags --libs gtk+-3.0)

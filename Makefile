CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99
OBJ = main.o automato.o processamento.o determinizacao.o
TARGET = Projeto-LFA

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

run: all
	./$(TARGET) entrada.txt

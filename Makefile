TARGET = my_mastermind
OBJ = my_mastermind.o mastermind_functions.o
SRC = my_mastermind.c mastermind_functions.c
CFLAGS = -Wall -Wextra -Werror

.PHONY : all clean fclean re

all : $(TARGET)

$(TARGET) : $(OBJ)
	gcc $(CFLAGS) -o $(TARGET) $(OBJ)

$(OBJ) : $(SRC)
	gcc $(CFLAGS) -c $(SRC)

clean:
	rm -f *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all
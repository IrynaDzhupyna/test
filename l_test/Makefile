NAME = codexion

HEADER = codexion.h

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCS = main.c\
       simulation.c\
       parser.c\
       dongles.c\
       coders.c\
       utils.c\
       print.c

OBJS = $(SRCS:.c=.o)

ARGS = 2 400 100 100 100 2 50 fifo

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	./$(NAME) $(ARGS)

valgrind:
	valgrind --leak-check=full ./$(NAME) $(ARGS)

.PHONY: all clean fclean re test valgrind 

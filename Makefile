
FLAGS = -Wall -Wextra -Werror -fsanitize=thread
CC = cc
SRC = philo.c monistop.c philo_utils.c philo_utils2.c philo_utils3.c philo_work.c
NAME = philo
OBJ = $(SRC:.c=.o)
RM = rm -f

all: $(NAME)

$(NAME) : $(OBJ)
	$(CC) $(FLAGS) $(OBJ) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(FLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean:
	$(RM) $(NAME)

re: fclean all
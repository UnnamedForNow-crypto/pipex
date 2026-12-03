# Builds pipex and manages object-file cleanup.
NAME		= pipex
CC		= cc
CFLAGS		= -Wall -Wextra -Werror
RM		= rm -f

SRCS		=  pipeline.c command_execution.c string_split.c string_utils.c string_length.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS)  $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all 

.SECONDARY: $(OBJS)

$(OBJS): pipex.h

.PHONY: all clean fclean re

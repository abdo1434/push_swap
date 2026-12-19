NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror -I.

SRCS = main.c \
	parsing/argv_to_list.c parsing/create_node.c parsing/duplicate.c \
	parsing/free_list.c parsing/ft_split.c parsing/ft_strcmp.c \
	parsing/get_flags.c parsing/parsing.c parsing/super_atoi.c \
	indexing/init_index.c indexing/assign_index.c \
	algorithms/simple.c algorithms/medium.c algorithms/complex.c \
	algorithms/adaptive.c algorithms/disorder.c algorithms/bring_top.c \
	algorithms/bring_max_index_to_top.c algorithms/push_chunks.c \
	algorithms/push_back_to_a.c \
	operations/sa.c operations/sb.c operations/ss.c operations/pa.c \
	operations/pb.c operations/ra.c operations/rb.c operations/rr.c \
	operations/rra.c operations/rrb.c operations/rrr.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

		CC = cc
		CFLAGS = -Wall -Wextra -Werror
		SRC_CLIENT = client.c
		SRC_SERVER = server.c
		OBJ_CLIENT = $(SRC_CLIENT:.c=.o)
		OBJ_SERVER = $(SRC_SERVER:.c=.o)
	
		NAME1 = client
		NAME2 = server
		all: $(NAME1) $(NAME2)
		$(NAME1): $(OBJ_CLIENT) 
			$(CC) $(CFLAGS) -c $< -o $@
		$(NAME2): $(OBJ_SERVER) 	
			$(CC) $(CFLAGS) -c $< -o $@
# 		LIBFT=./libft.a 
# 		$(LIBFT)= make -C ./libft
		%.o : %.c
 			$(CC) $(CFLAGS) -c $< -o $@
		clean:
			rm -f $(OBJ_CLIENT) $(OBJ_SERVER)
		fclean: clean
			rm -f $(NAME1) $(NAME2)
 		re : fclean all
 		.PHONY: all clean fclean re
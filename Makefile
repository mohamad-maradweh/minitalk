		CC = cc
		CFLAGS = -Wall -Wextra -Werror
		SRC_CLIENT = client.c
		SRC_SERVER = server.c
		OBJ_CLIENT = $(SRC_CLIENT:.c=.o)
		OBJ_SERVER = $(SRC_SERVER:.c=.o)
	
		CLIENT = client
		SERVER = server
		all: $(CLIENT) $(SERVER)
		$(CLIENT): $(OBJ_CLIENT) $(LIBFT)
			$(CC) $(CFLAGS) -c $< -o $@
		$(SERVER): $(OBJ_SERVER) $(LIBFT)	
			$(CC) $(CFLAGS) -c $< -o $@
		LIBFT=./libft.a 
		$(LIBFT)= make -C ./libft
		%.o : %.c
			$(CC) $(CFLAGS) -c $< -o $@
		clean:
			rm -f $(OBJ_CLIENT) $(OBJ_SERVER)
		fclean: clean
			rm -f $(CLIENT) $(SERVER)
		re : fclean all
		.PHONY: all clean fclean re
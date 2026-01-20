		CC = cc
		CFLAGS = -Wall -Wextra -Werror
		SRC_CLIENT = client.c
		SRC_SERVER = server.c
		OBJ_CLIENT = $(SRC_CLIENT:.c=.o)
		OBJ_SERVER = $(SRC_SERVER:.c=.o)
	
		CLIENT = client
		SERVER = server
		all: $(CLIENT) $(SERVER)
		$(CLIENT): $(OBJ_CLIENT)
			$(CC) $(CFLAGS) -c $< -o $@
		$(SERVER): $(OBJ_SERVER)
			$(CC) $(CFLAGS) -c $< -o $@
		%.o : %.c
			$(CC) $(CFLAGS) -c $< -o $@
		clean:
			rm -f $(OBJ_CLIENT) $(OBJ_SERVER)
		fclean: clean
			rm -f $(CLIENT) $(SERVER)
		re : fclean all
		.PHONY: all clean fclean re
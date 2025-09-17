# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/15 01:13:59 by alebarbo          #+#    #+#              #
#    Updated: 2025/09/17 03:13:29 by alebarbo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc -Wall -Wextra -Werror -ggdb
INC = -Ift_printf
LIB = -Lft_printf -lftprintf
SERVER_SRC = ft_server.c
BONUS_SERVER_SRC = ft_server_bonus.c
CLIENT_SRC = ft_client.c
BONUS_CLIENT_SRC = ft_client_bonus.c
SERVER_OBJ = $(SERVER_SRC:.c=.o)
BONUS_SERVER_OBJ = $(BONUS_SERVER_SRC:.c=.o)
CLIENT_OBJ = $(CLIENT_SRC:.c=.o)
BONUS_CLIENT_OBJ = $(BONUS_CLIENT_SRC:.c=.o)
SERVER_NAME = server
CLIENT_NAME= client
BONUS_SERVER_NAME = server_bonus
BONUS_CLIENT_NAME = client_bonus

.PHONY: all bonus ft_printf re fclean clean

all: ft_printf $(SERVER_NAME) $(CLIENT_NAME)

bonus: ft_printf $(BONUS_SERVER_NAME) $(BONUS_CLIENT_NAME)

re: fclean all

$(BONUS_SERVER_NAME): $(BONUS_SERVER_OBJ)
	$(CC) $(INC) $^ $(LIB) -o $@

$(BONUS_CLIENT_NAME): $(BONUS_CLIENT_OBJ)
	$(CC) $(INC) $^ $(LIB) -o $@

$(SERVER_NAME): $(SERVER_OBJ)
	$(CC) $(INC) $^ $(LIB) -o $@

$(CLIENT_NAME): $(CLIENT_OBJ)
	$(CC) $(INC) $^ $(LIB) -o $@

$(BONUS_SERVER_OBJ): $(BONUS_SERVER_SRC)
	$(CC) $(INC) -c $^

$(SERVER_OBJ): $(SERVER_SRC)
	$(CC) $(INC) -c $^

$(BONUS_CLIENT_OBJ): $(BONUS_CLIENT_SRC)
	$(CC) $(INC) -c $^

$(CLIENT_OBJ): $(CLIENT_SRC)
	$(CC) $(INC) -c $^

ft_printf:
	$(MAKE) -C ./ft_printf/ all

fclean: clean
	rm -rf $(SERVER_NAME) $(CLIENT_NAME) $(BONUS_SERVER_NAME) $(BONUS_CLIENT_NAME)
	$(MAKE) -C ./ft_printf/ fclean

clean:
	rm -rf $(SERVER_OBJ) $(CLIENT_OBJ) $(BONUS_SERVER_OBJ) $(BONUS_CLIENT_OBJ)
	$(MAKE) -C ./ft_printf/ clean
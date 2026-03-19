NAME = megaphone
SRC = megaphone.cpp
CXX = c++

$(NAME): $(SRC)
	$(CXX) $(SRC) -o $(NAME)

clean:
	rm -f $(NAME)

fclean: clean

all: $(NAME)

re: fclean all

.PHONY: all clean fclean re
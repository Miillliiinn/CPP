NAME = phonebook
SRC = main.cpp contact.cpp addcontact.cpp utils.cpp \
		displaycontact.cpp displaycontactdetails.cpp
OBJ = $(SRC:.cpp=.o)

CXX = c++

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CXX) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

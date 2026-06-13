NAME_EX00 = btc
NAME_EX01 = RPN
NAME_EX02 = PmergeMe

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRC_EX00 = ex00/main.cpp ex00/BitcoinExchange.cpp
SRC_EX01 = ex01/main.cpp ex01/RPN.cpp
SRC_EX02 = ex02/main.cpp ex02/PmergeMe.cpp

OBJ_EX00 = $(SRC_EX00:.cpp=.o)
OBJ_EX01 = $(SRC_EX01:.cpp=.o)
OBJ_EX02 = $(SRC_EX02:.cpp=.o)

all: $(NAME_EX00) $(NAME_EX01) $(NAME_EX02)

$(NAME_EX00): $(OBJ_EX00)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(NAME_EX01): $(OBJ_EX01)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(NAME_EX02): $(OBJ_EX02)
	$(CXX) $(CXXFLAGS) -o $@ $^

ex00: $(NAME_EX00)
ex01: $(NAME_EX01)
ex02: $(NAME_EX02)

clean:
	rm -f $(OBJ_EX00) $(OBJ_EX01) $(OBJ_EX02)

fclean: clean
	rm -f $(NAME_EX00) $(NAME_EX01) $(NAME_EX02)

re: fclean all

.PHONY: all clean fclean re ex00 ex01 ex02
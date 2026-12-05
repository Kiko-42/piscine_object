NAME     = work
CXX      = c++
CXXFLAGS = -Wall -Wextra -Werror -MMD -MP
CXXFLAGS += -fsanitize=address -g
# CXXFLAGS += -Wconversion

SRCS = main.cpp Worker.cpp Worker_test.cpp Workshop.cpp Workshop_test.cpp Shovel.cpp Hammer.cpp
OBJS = $(SRCS:.cpp=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re

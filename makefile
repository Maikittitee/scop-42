NAME    := scop

CXX     := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror \
            -DGL_SILENCE_DEPRECATION \
            -I includes \
            $(shell sdl2-config --cflags)

LDFLAGS := $(shell sdl2-config --libs) -framework OpenGL

SRCS    := srcs/main.cpp \
           srcs/Window.cpp \
           srcs/Camera.cpp \
           srcs/SceneView.cpp \
           srcs/StateRenderer.cpp \
           srcs/ShaderRenderer.cpp \
           srcs/TriangleRenderer.cpp \
           srcs/PyramidRenderer.cpp

OBJS    := $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

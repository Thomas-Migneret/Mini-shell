##
## Epitech Project, 2025
## File desciption :
## Makefile
##

SRC	=	lib/my/key/key.c lib/my/key/exec_pipe.c lib/my/key/set_pipe.c lib/my/tool/tool2.c lib/my/exec/find_command.c lib/my/environnement/path_array.c lib/my/environnement/env.c lib/my/environnement/unsetenv.c lib/my/environnement/setenv.c lib/my/environnement/cd.c lib/my/exec/base.c lib/my/exec/compare.c lib/my/tool/tool.c lib/my/help.c lib/my/exec/execute.c lib/my/tool/my_str_to_word_array.c

OBJ	=	$(SRC:.c=.o)

NAME	=	main.c

TARGET	=	libmy.a

all: $(NAME)

$(NAME): $(OBJ)
	ar cr $(TARGET) $(OBJ)
	clang -o mysh $(NAME) -L. -lmy -lcrypt -g3

clean:
	rm -f ./lib/my/*.o
	rm -f ./lib/my/tool/*.o
	rm -f ./lib/my/environnement/*.o
	rm -f ./lib/my/exec/*.o
	rm -f ./lib/my/key/*.o

fclean: clean
	rm -f $(TARGET)

re:	fclean all

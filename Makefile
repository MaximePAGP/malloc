ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME			= libft_malloc_${HOSTTYPE}.so
LINK			= libft_malloc.so


DEBUG_TRACE		= 0

CC				= cc

SRCS			= 	./srcs/malloc.c \
				  	./srcs/free.c \
					./srcs/realloc.c \
					./srcs/segment.c \
					./srcs/zone.c \
					./srcs/block.c \
					./srcs/show_alloc_mem.c \
					./srcs/show_alloc_mem_ex.c \
					./srcs/align_address.c \
					./srcs/ft_putnbr.c \
					./srcs/ft_putbnr_base.c \
					./srcs/ft_write.c \
					./srcs/mutex.c \
					./srcs/debug.c \
					./srcs/print_hexa_address.c \

OBJS_DIR		= .objs

OBJS			=	${SRCS:%.c=$(OBJS_DIR)/%.o}

DEPS			= 	${OBJS:.o=.d}

CFLAGS			= -Wall -Wextra -Werror -fPIC -MMD -MP -I ./inc -D DEBUG_TRACE=${DEBUG_TRACE}

$(OBJS_DIR)/%.o: %.c Makefile
			@mkdir -p $(dir $@)
			${CC} ${CFLAGS} -c $< -o $@

${NAME}:	${OBJS}
			$(CC) -shared $(OBJS) -o $(NAME) -Wl,--version-script=version.script
			ln -sf $(NAME) $(LINK)

-include ${DEPS}

all:		${NAME}

clean:
			rm -rf ${OBJS_DIR}

fclean:		clean
			rm -f ${NAME}

re:			fclean all

.PHONY:		all clean fclean re test
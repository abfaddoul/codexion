NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INCLUDES = -Iinclude

SRCS = \
src/main.c \
src/cleanup/cleanup.c \
src/coder/coder_actions.c \
src/coder/coder_routine.c \
src/coder/coder_state.c \
src/dongle/cooldown.c \
src/dongle/release.c \
src/init/init_coders.c \
src/init/init_dongles.c \
src/init/init_scheduler.c \
src/init/init_simulation.c \
src/monitor/monitor_routine.c \
src/parsing/parse_args.c \
src/parsing/validate_args.c \
src/scheduler/acquire.c \
src/scheduler/acquire_3.c \
src/scheduler/acquire_2.c \
src/scheduler/comparator.c \
src/scheduler/heap.c \
src/scheduler/heap_2.c \
src/scheduler/request_queue.c \
src/scheduler/scheduler.c \
src/utils/error.c \
src/utils/logger.c \
src/utils/safe_access.c \
src/utils/safe_access_2.c \
src/utils/time_utils.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(INCLUDES) -o $(NAME)

src/%.o: src/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
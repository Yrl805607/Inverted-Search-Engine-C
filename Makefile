CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99

TARGET = Inverted_Search

SRCS = main.c create_database.c create_indexlist.c display_output.c \
       input_from_user.c read_datafile.c search.c store_word.c \
       string_token.c write_databasefile.c hash_utils.c

OBJS = $(SRCS:.c=.o)
HDRS = inverted_search.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
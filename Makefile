CC = gcc
#leave the tabs in here, make considers them control characters
# Linux for now - I'll try compiling on win7 later
TARGET = hbrl
CFLAGS = -Wall -I -Werror
#LDFLAGS = -lGL -lGLU -lglut -lm ./libSOIL.a

src = *.c map/*.c
obj = $(src:.c=.o)

all: $(TARGET)

debug: CFLAGS += -g
debug: all

$(TARGET): $(obj)
	@echo linking $(TARGET)
	@$(CC) -o $@ $^ $(CFLAGS)

.PHONY:
clean:
	@echo cleaning $(obj)
	@rm -f $(obj) $(TARGET)

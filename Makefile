CC := gcc
CFLAGS := -g -Werror -Wall -Iinclude
OBJDIR := obj
DISTDIR := dist
SRCDIR := src

# find all .c files under src
SRCFILES := $(shell find $(SRCDIR) -name "*.c")
# turn src/foo/bar.c into obj/foo/bar.o
OBJFILES := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCFILES))

TARGET := $(DISTDIR)/httpdf

.PHONY: all clean dirs

all: dirs $(TARGET) clean

dirs:
	@mkdir -p $(OBJDIR) $(DISTDIR)

# link step
$(TARGET): $(OBJFILES)
	$(CC) $(CFLAGS) -o $@ $^

# compile step
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

# The kernel debugger: a flat binary run at KDEBUG_START (the kernel's
# include/vmlayout.h) with paging off. It isn't booted unless asked for.
BIN_NAME = kdebug
C_CODE = entry.c libhelp.c
ASM_CODE = start.s
CLEAN = kdebug.bin kdebug.elf

all: kdebug.bin kdebug.elf

INSTALL_BINS = kdebug.bin
INSTALL_LIBS =
INSTALL_HEADERS =

CFLAGS += -Iinclude -I$(STAGING)/include

include $(BUILD_HELPERS)/Makefile.common

TARGET   := pcbox360
SOURCES  := source
CFILES   := $(wildcard source/*.c)

ifeq ($(strip $(DEVKITXENON)),)
$(error Defina DEVKITXENON, ex: /usr/local/xenon)
endif

CC      := xenon-gcc
CFLAGS  := -O2 -Wall -mcpu=cell -mtune=cell -m32 -fno-pic -mpowerpc64 \
           -DXENON -I$(DEVKITXENON)/usr/include -Isource
LDFLAGS := -n -T $(DEVKITXENON)/app.lds -L$(DEVKITXENON)/usr/lib/xenon \
           -L$(DEVKITXENON)/xenon/lib/32
LIBS    := -lxenon -lm

all: $(TARGET).elf32

$(TARGET).elf: $(CFILES)
	$(CC) $(CFLAGS) $(CFILES) -o $@ $(LDFLAGS) $(LIBS)

$(TARGET).elf32: $(TARGET).elf
	xenon-objcopy -O elf32-powerpc --adjust-vma 0x80000000 $< $@
	xenon-strip $@

clean:
	rm -f $(TARGET).elf $(TARGET).elf32

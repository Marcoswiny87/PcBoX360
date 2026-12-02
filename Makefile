TARGET   := pcbox360
CFILES   := $(wildcard source/*.c)

ifeq ($(strip $(DEVKITXENON)),)
$(error Defina DEVKITXENON, ex: /usr/local/xenon)
endif

CC      := xenon-gcc
CFLAGS  := -O2 -Wall -mcpu=cell -mtune=cell -m32 -fno-pic -mpowerpc64 \
           -DXENON -I$(DEVKITXENON)/usr/include -Isource

# Acha sozinho a pasta onde esta o libxenon.a
XENON_LIBDIR := $(patsubst %/,%,$(dir $(firstword $(shell find $(DEVKITXENON) -name libxenon.a 2>/dev/null))))

LDFLAGS := -n -T $(DEVKITXENON)/app.lds \
           -L$(XENON_LIBDIR) \
           -L$(DEVKITXENON)/xenon/lib \
           -L$(DEVKITXENON)/usr/lib \
           -L$(DEVKITXENON)/usr/lib/xenon \
           -L$(DEVKITXENON)/xenon/lib/32
LIBS    := -lxenon -lm

# Gera 2 programas: o completo e o "seguro" (so texto, para testar)
all: $(TARGET).elf32 $(TARGET)-seguro.elf32

$(TARGET).elf: $(CFILES)
	$(CC) $(CFLAGS) $(CFILES) -o $@ $(LDFLAGS) $(LIBS)

$(TARGET)-seguro.elf: $(CFILES)
	$(CC) $(CFLAGS) -DPCBOX_SAFE $(CFILES) -o $@ $(LDFLAGS) $(LIBS)

%.elf32: %.elf
	xenon-objcopy -O elf32-powerpc --adjust-vma 0x80000000 $< $@
	xenon-strip $@

clean:
	rm -f *.elf *.elf32

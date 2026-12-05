NAME = libmlx.dylib
SWIFTC = swiftc
SWIFT_SRC = interface.swift mlx_image.swift mlx_window.swift mlx_init.swift
C_SRC = mlx_xpm.c mlx_png.c mlx_string_put.c
C_OBJ = $(C_SRC:.c=.o)
CFLAGS = -O3 -std=gnu17

all: $(NAME)

$(NAME): $(SWIFT_SRC) $(C_OBJ) Makefile
	$(SWIFTC) -module-name mlx -module-cache-path .module-cache \
		-emit-library $(SWIFT_SRC) $(C_OBJ) -lz \
		-Xlinker -install_name -Xlinker @rpath/$(NAME) -o $@

$(C_OBJ): mlx.h
mlx_xpm.o: mlx_rgb.c
mlx_string_put.o: font.c

clean:
	rm -rf .module-cache
	rm -f $(NAME) $(C_OBJ) $(SWIFT_SRC:.swift=.o) *.swiftmodule *.swiftdoc *.swiftsourceinfo

.PHONY: all clean
.DELETE_ON_ERROR:


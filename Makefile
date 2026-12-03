Makefile

BUILD_DIR=build
ROM_NAME=dungeonquest.z64

include $(N64_INST)/include/n64.mk

src = dungeonquest.code.c

all: $(ROM_NAME)

$(ROM_NAME): $(src:%.c=$(BUILD_DIR)/%.o)
	$(N64_LD) -o $(BUILD_DIR)/$(ROM_NAME) $^

clean:
	rm -rf $(BUILD_DIR) $(ROM_NAME)

.PHONY: all clean

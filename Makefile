#  A simple Make file with the following functionality:
#
#   * Out-of-source builds (object files get dumped in a separate directory from the source)
#   * Automatic (and accurate!) header dependencies
#   * Automatic determination of list of object/source files
#   * Automatic generation of include directory flags
#
#  Source: https://spin.atomicobject.com/2016/08/26/makefile-c-projects/

TARGET_COMP ?= comp
TARGET_ASMB ?= asmb

BUILD_DIR ?= ./build

# Common includes
INC_DIRS := $(shell find ./src -type d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

CPPFLAGS ?= $(INC_FLAGS) -MMD -MP
CXXFLAGS=-g -std=c++11 -Wall

# --- Compiler (comp) ---
COMP_SRCS := $(shell find ./src/compiler -name *.cpp -or -name *.c -or -name *.s) ./src/main.cpp
COMP_OBJS := $(COMP_SRCS:%=$(BUILD_DIR)/%.o)
COMP_DEPS := $(COMP_OBJS:.o=.d)

# --- Assembler (asmb) ---
ASMB_SRCS := $(shell find ./src/asmb -name *.cpp -or -name *.c -or -name *.s)
ASMB_OBJS := $(ASMB_SRCS:%=$(BUILD_DIR)/%.o)
ASMB_DEPS := $(ASMB_OBJS:.o=.d)

# --- Targets ---
all: $(TARGET_COMP) $(TARGET_ASMB)

$(TARGET_COMP): $(COMP_OBJS)
	$(CXX) $(COMP_OBJS) -o $(TARGET_COMP) $(LDFLAGS)

$(TARGET_ASMB): $(ASMB_OBJS)
	$(CXX) $(ASMB_OBJS) -o $(TARGET_ASMB) $(LDFLAGS)

# --- Rules ---
# Assembly
$(BUILD_DIR)/%.s.o: %.s
	$(MKDIR_P) $(dir $@)
	$(AS) $(ASFLAGS) -c $< -o $@

# C source
$(BUILD_DIR)/%.c.o: %.c
	$(MKDIR_P) $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# C++ source
$(BUILD_DIR)/%.cpp.o: %.cpp
	$(MKDIR_P) $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

.PHONY: clean all

clean:
	$(RM) -r $(BUILD_DIR) $(TARGET_COMP) $(TARGET_ASMB) $(TARGET_COMP).exe $(TARGET_ASMB).exe

-include $(COMP_DEPS) $(ASMB_DEPS)

MKDIR_P ?= mkdir -p

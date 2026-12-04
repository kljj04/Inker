# Makefiles/Utils.mk
# Inker Project
# Copyright (C) 2026 Inker Developer kljj04

MKDIR_P = mkdir -p "$(1)"
RM_RF = rm -rf -- "$(1)"

PRINT_YELLOW = printf '\033[33m%s\033[0m\n' '$(1)'
PRINT_CYAN = printf '\033[36m%s\033[0m\n' '$(1)'
PRINT_PURPLE = printf '\033[35m%s\033[0m\n' '$(1)'
PRINT_GREEN = printf '\033[32m%s\033[0m\n' '$(1)'
PRINT_RED = printf '\033[31m%s\033[0m\n' '$(1)'

Format:
	@$(call PRINT_CYAN,Formatting source files...)
	@$(CLANG_FORMAT) -i $(FORMAT_SRCS)
	@$(call PRINT_GREEN,Format complete.)

Clean:
	@$(call PRINT_YELLOW,Cleaning build artifacts...)
	@$(call RM_RF,Build)
	@$(call PRINT_GREEN,Clean complete.)
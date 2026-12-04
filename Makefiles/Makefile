# Makefiles/Makefile
# Inker Project
# Copyright (C) 2026 Inker Developer kljj04

.DEFAULT_GOAL := All

MAKEFLAGS += --no-print-directory --silent

include Makefiles/Configs.mk
include Makefiles/Utils.mk
include Makefiles/Inker.mk
include Makefiles/Inkerd.mk

.PHONY: All Clean Format Inker Inkerd CompileInker LinkInker CompileInkerd LinkInkerd

All: $(INKER_TARGET) $(INKERD_TARGET)

-include $(COMMON_DEPS)
-include $(INKER_DEPS)
-include $(INKERD_DEPS)
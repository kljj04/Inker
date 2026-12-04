# Makefiles/Inker.mk
# Inker Project
# Copyright (C) 2026 Inker Developer kljj04

Build/Objects/Inker/%.o: Inker/%.c
	@$(call MKDIR_P,$(dir $@))
	@$(call PRINT_CYAN,[CC] $<)
	@$(CC) $(INKER_CFLAGS) -c $< -o $@

CompileInker: $(INKER_OBJS)

$(INKER_TARGET): $(INKER_OBJS)
	@$(call MKDIR_P,$(dir $@))
	@$(call PRINT_PURPLE,[LD] $@)
	@$(CC) $(INKER_LDFLAGS) $^ -o $@
	@$(call PRINT_GREEN,[OK] Built $@)

LinkInker: $(INKER_TARGET)

Inker: LinkInker
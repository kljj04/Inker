# Makefiles/Inkerd.mk
# Inker Project
# Copyright (C) 2026 Inker Developer kljj04

Build/Objects/Inkerd/%.o: Inkerd/%.c
	@$(call MKDIR_P,$(dir $@))
	@$(call PRINT_CYAN,[CC] $<)
	@$(CC) $(INKERD_CFLAGS) -c $< -o $@

CompileInkerd: $(INKERD_OBJS)

$(INKERD_TARGET): $(INKERD_OBJS)
	@$(call MKDIR_P,$(dir $@))
	@$(call PRINT_PURPLE,[LD] $@)
	@$(CC) $(INKERD_LDFLAGS) $^ -o $@
	@$(call PRINT_GREEN,[OK] Built $@)

LinkInkerd: $(INKERD_TARGET)

Inkerd: LinkInkerd
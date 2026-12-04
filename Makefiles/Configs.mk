# Makefiles/Configs.mk
# Inker Project
# Copyright (C) 2026 Inker Developer kljj04

CC           := clang
LD           := ld.lld
AR           := llvm-ar
CLANG_FORMAT := clang-format-21
PYTHON       := python3

RWildcard     = $(foreach d,$(wildcard $(1:=/*)),$(call RWildcard,$d,$2) $(filter $(subst *,%,$2),$d))

DEPFLAGS     := -MMD -MP

INKER_TARGET  := Build/Binaries/inker
INKERD_TARGET := Build/Binaries/inkerd

INKER_SRCS    := $(call RWildcard,Inker/Source,*.c)
INKERD_SRCS   := $(call RWildcard,Inkerd/Source,*.c)

INKER_OBJS    := $(patsubst %.c,Build/Objects/%.o,$(INKER_SRCS))
INKERD_OBJS   := $(patsubst %.c,Build/Objects/%.o,$(INKERD_SRCS))

INKER_DEPS    := $(INKER_OBJS:.o=.d)
INKERD_DEPS   := $(INKERD_OBJS:.o=.d)

INKER_CFLAGS  := -std=c23 -Wall -Wextra -Wunused-variable -fcolor-diagnostics \
                 $(DEPFLAGS) -ICommon -IInker/Include

INKERD_CFLAGS := -std=c23 -Wall -Wextra -Wunused-variable -fcolor-diagnostics \
                 $(DEPFLAGS) -ICommon -IInkerd/Include

INKER_LDFLAGS  := -fuse-ld=lld
INKERD_LDFLAGS := -fuse-ld=lld

FORMAT_EXCLUDE_SRCS :=
FORMAT_ALL_SRCS     := $(call RWildcard,Common,*.h) \
                       $(call RWildcard,Inker,*.c)  $(call RWildcard,Inker,*.h)  \
                       $(call RWildcard,Inkerd,*.c) $(call RWildcard,Inkerd,*.h)
FORMAT_SRCS         := $(filter-out $(FORMAT_EXCLUDE_SRCS),$(FORMAT_ALL_SRCS))
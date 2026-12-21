BUILD_PATH := $(abspath $(PROJECT_DIR)/$(PROFILE))
VERSION_FILE := $(BUILD_PATH)/../app_version.h

# 默认版本号（Git 获取失败时使用）
DEFAULT_VERSION := 1231

# Git 提交日期（年份只保留低两位）
GIT_DATE   := $(shell git log -1 --format=%cs 2>/dev/null)
VSC_YEAR   := $(shell echo $(GIT_DATE) | cut -d- -f1 | sed 's/^20//')
VSC_MONTH  := $(shell echo $(GIT_DATE) | cut -d- -f2 | sed 's/^0*//')
VSC_DAY    := $(shell echo $(GIT_DATE) | cut -d- -f3 | sed 's/^0*//')

# 编译日期（年份只保留低两位）
BUILD_YEAR  := $(shell date +%y)
BUILD_MONTH := $(shell date +%-m)
BUILD_DAY   := $(shell date +%-d)

# 编译时间
BUILD_HOUR   := $(shell date +%-H)
BUILD_MINUTE := $(shell date +%-M)
BUILD_SECOND := $(shell date +%-S)

# Git 仓库检测
GIT_DIR := $(shell git rev-parse --git-dir 2>/dev/null)

ifneq ($(strip $(GIT_DIR)),)
  VCS_TYPE    := git
  CURRENT_REV := $(shell git rev-parse --short=8 HEAD 2>/dev/null)
  LAST_REV    := $(CURRENT_REV)
  LAST_AUTHOR := $(shell git log -1 --format=%an 2>/dev/null)
  LAST_DATE   := $(shell git log -1 --format=%cs 2>/dev/null)
else
  VCS_TYPE    := none
  CURRENT_REV := $(DEFAULT_VERSION)
  LAST_REV    := $(DEFAULT_VERSION)
  LAST_DATE   := 2000-01-01
endif

# Git 场景下版本号添加 0x 前缀表示十六进制哈希值
ifeq ($(VCS_TYPE),git)
  APP_VERSION_VAL := 0x$(LAST_REV)
else
  APP_VERSION_VAL := $(LAST_REV)
endif

# Git 提交日期获取失败时给默认值
ifeq ($(strip $(VSC_YEAR)),)
  VSC_YEAR := 0
endif
ifeq ($(strip $(VSC_MONTH)),)
  VSC_MONTH := 0
endif
ifeq ($(strip $(VSC_DAY)),)
  VSC_DAY := 0
endif

.PHONY: all version info clean

all: version

info:
	@echo "VCS Type             : $(VCS_TYPE)"
	@echo "Current Version      : $(CURRENT_REV)"
	@echo "Last Changed Author  : $(LAST_AUTHOR)"
	@echo "Last Changed Rev     : $(LAST_REV)"
	@echo "Last Changed Date    : $(LAST_DATE)"

version: info
	@echo "========================================"
	@echo "VCS Type             : $(VCS_TYPE)"
	@echo "Current Version      : $(CURRENT_REV)"
	@echo "Last Changed Rev     : $(LAST_REV)"
	@echo "Last Changed Date    : $(LAST_DATE)"
	@echo "Build Date           : $(BUILD_YEAR)-$(BUILD_MONTH)-$(BUILD_DAY)"
	@echo "Build Time           : $(BUILD_HOUR):$(BUILD_MINUTE):$(BUILD_SECOND)"
	@echo "========================================"

	$(file >$(VERSION_FILE),#ifndef _APP_VERSION_H)
	$(file >>$(VERSION_FILE),#define _APP_VERSION_H)
	$(file >>$(VERSION_FILE),)
	$(file >>$(VERSION_FILE),#define APP_VSC_VERSION ($(APP_VERSION_VAL)))
	$(file >>$(VERSION_FILE),#define APP_VSC_YEAR    ($(VSC_YEAR)))
	$(file >>$(VERSION_FILE),#define APP_VSC_MONTH   ($(VSC_MONTH)))
	$(file >>$(VERSION_FILE),#define APP_VSC_DAY     ($(VSC_DAY)))
	$(file >>$(VERSION_FILE),)
	$(file >>$(VERSION_FILE),#define APP_BUILD_YEAR   ($(BUILD_YEAR)))
	$(file >>$(VERSION_FILE),#define APP_BUILD_MONTH  ($(BUILD_MONTH)))
	$(file >>$(VERSION_FILE),#define APP_BUILD_DAY    ($(BUILD_DAY)))
	$(file >>$(VERSION_FILE),)
	$(file >>$(VERSION_FILE),#define APP_BUILD_HOUR   ($(BUILD_HOUR)))
	$(file >>$(VERSION_FILE),#define APP_BUILD_MINUTE ($(BUILD_MINUTE)))
	$(file >>$(VERSION_FILE),#define APP_BUILD_SECOND ($(BUILD_SECOND)))
	$(file >>$(VERSION_FILE),)
	$(file >>$(VERSION_FILE),#endif)
	@echo "$(VERSION_FILE) updated."

clean:
	@rm -f "$(VERSION_FILE)"

###############################################################################
# Image Generation Makefile
#
# OUT
#  └─> RPRC
#       └─> APPIMAGE
#             └─> APPIMAGE.HS_FS
#
# Additional output:
#  OUT -> ASM (disassembly)
#
# @author     wenjunf
# @date       2026.06.07
###############################################################################

BOOTIMAGE_PATH := $(abspath $(PROFILE))

OUTFILE := $(BOOTIMAGE_PATH)/$(OUTNAME).out

BOOTIMAGE_RPRC_NAME := $(BOOTIMAGE_PATH)/$(OUTNAME).rprc

BOOTIMAGE_APPIMAGE_NAME := $(BOOTIMAGE_PATH)/$(OUTNAME).appimage

BOOTIMAGE_NAME := $(BOOTIMAGE_PATH)/$(OUTNAME).appimage.hs_fs
BOOTIMAGE_ASM_NAME := $(BOOTIMAGE_PATH)/$(OUTNAME).asm

TOOL_PATH ?=

###############################################################################
# Disassembly Tool Configuration
###############################################################################
# In CCS builds, CG_TOOL_ROOT normally points to the TI compiler toolchain root.
# You may override TI_CGT_PATH or TI_OBJDUMP from the make command line.
TI_CGT_PATH ?= $(CG_TOOL_ROOT)
ifeq ($(strip $(TI_OBJDUMP)),)
ifeq ($(strip $(TI_CGT_PATH)),)
TI_OBJDUMP := tiarmobjdump.exe
else
TI_OBJDUMP := $(TI_CGT_PATH)/bin/tiarmobjdump.exe
endif
endif

###############################################################################
# Tool Path Check
###############################################################################

SKIP_BOOTIMAGE := 0

ifeq ($(strip $(TOOL_PATH)),)
SKIP_BOOTIMAGE := 1
else ifeq ($(wildcard $(TOOL_PATH)),)
$(warning TOOL_PATH '$(TOOL_PATH)' does not exist, skip generating boot image)
SKIP_BOOTIMAGE := 1
endif

# If TI_OBJDUMP is a path, check that it exists. If it is just a command name,
# let the shell resolve it through PATH.
SKIP_DISASM := 0
ifneq ($(findstring /,$(TI_OBJDUMP)),)
ifeq ($(wildcard $(TI_OBJDUMP)),)
$(warning TI_OBJDUMP '$(TI_OBJDUMP)' does not exist, skip generating ASM file)
SKIP_DISASM := 1
endif
endif

###############################################################################
# Debug Information
###############################################################################

$(info ================================================================)
$(info IMAGE GENERATION CONFIGURATION)
$(info ------------------------------------------------)
$(info PROFILE                = $(PROFILE))
$(info OUTNAME                = $(OUTNAME))
$(info CORE_ID                = $(CORE_ID))
$(info TOOL_PATH              = $(TOOL_PATH))
$(info TI_CGT_PATH            = $(TI_CGT_PATH))
$(info TI_OBJDUMP             = $(TI_OBJDUMP))
$(info ------------------------------------------------)
$(info OUTFILE                = $(OUTFILE))
$(info ASM_FILE               = $(BOOTIMAGE_ASM_NAME))
$(info RPRC_FILE              = $(BOOTIMAGE_RPRC_NAME))
$(info APPIMAGE_FILE          = $(BOOTIMAGE_APPIMAGE_NAME))
$(info HS_FS_FILE             = $(BOOTIMAGE_NAME))
$(info ================================================================)

###############################################################################
# Default Target
###############################################################################

ifeq ($(SKIP_BOOTIMAGE),1)

all:
	@echo "Boot image generation skipped."

else

all: $(BOOTIMAGE_NAME)

endif

# Generate the assembly file as part of the default build when the disassembler
# is available. The output name follows OUTNAME, so each core/profile gets its
# own .asm alongside its .out file.
ifeq ($(SKIP_DISASM),0)
all: $(BOOTIMAGE_ASM_NAME)

.PHONY: disasm
disasm: $(BOOTIMAGE_ASM_NAME)

$(BOOTIMAGE_ASM_NAME): $(OUTFILE)
	@echo ================================================================
	@echo Disassembling OUT file
	@echo ------------------------------------------------
	@echo Input : $<
	@echo Output: $@
	@echo Tool  : $(TI_OBJDUMP)
	@echo ================================================================
	#@"$(TI_OBJDUMP)" -d -S "$<" > "$@" && echo "Disassembly finished: $@"
	@"$(TI_OBJDUMP)" -d -l "$<" > "$@" && echo "Disassembly finished: $@"

else

.PHONY: disasm
disasm:
	@echo "ERROR: TI disassembler not found: $(TI_OBJDUMP)"
	@echo "Set TI_CGT_PATH or TI_OBJDUMP to the correct TI Arm Clang toolchain path."
	@exit 1

endif

###############################################################################
# APPIMAGE -> APPIMAGE.HS_FS
###############################################################################

$(BOOTIMAGE_NAME): $(BOOTIMAGE_APPIMAGE_NAME)

	@echo ================================================================
	@echo Signing APPIMAGE
	@echo ------------------------------------------------
	@echo Input : $<
	@echo Output: $@
	@echo ================================================================

	"$(TOOL_PATH)/appimage_x509_cert_gen.exe" \
		--bin "$<" \
		--authtype 1 \
		--key "$(TOOL_PATH)/rom_degenerateKey.pem" \
		--output "$@"

###############################################################################
# RPRC -> APPIMAGE
###############################################################################

$(BOOTIMAGE_APPIMAGE_NAME): $(BOOTIMAGE_RPRC_NAME)

	@echo ================================================================
	@echo Generating APPIMAGE
	@echo ------------------------------------------------
	@echo Input : $<
	@echo Output: $@
	@echo CORE_ID: $(CORE_ID)
	@echo ================================================================

	"$(TOOL_PATH)/MulticoreImageGen.exe" \
		LE 55 \
		"$@" \
		$(CORE_ID) \
		"$<"

###############################################################################
# OUT -> RPRC
###############################################################################

$(BOOTIMAGE_RPRC_NAME): $(OUTFILE)

	@echo ================================================================
	@echo Generating RPRC
	@echo ------------------------------------------------
	@echo Input : $<
	@echo Output: $@
	@echo ================================================================

	"$(TOOL_PATH)/out2rprc.exe" \
		"$<" \
		"$@"

###############################################################################
# Clean Generated Files
###############################################################################

clean_image:

	-rm -f "$(BOOTIMAGE_RPRC_NAME)"
	-rm -f "$(BOOTIMAGE_APPIMAGE_NAME)"
	-rm -f "$(BOOTIMAGE_NAME)"
	-rm -f "$(BOOTIMAGE_ASM_NAME)"
	@echo Clean image and assembly files finished.

.PHONY: all clean_image
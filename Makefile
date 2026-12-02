YEAR := 2026

CXX ?= c++
# compile_flags.txt is shared with clangd, so the editor and the build agree.
CXXFLAGS := $(shell cat compile_flags.txt)
RELEASE_FLAGS := -O2
DEBUG_FLAGS := -O0 -g -fsanitize=address,undefined -fno-sanitize-recover=all

# DAY defaults to the newest day in src/. For `make new` it is the one after that.
LATEST := $(shell ls -d src/day[0-9][0-9] 2>/dev/null | tail -n 1 | sed 's/.*day0*//')
ifneq ($(filter new,$(MAKECMDGOALS)),)
DAY ?= $(shell echo $$(($(or $(LATEST),0) + 1)))
else
DAY ?= $(LATEST)
endif

# N is the day without leading zeros (1), D is padded (01).
N := $(shell echo '$(DAY)' | grep -Ex '0?[1-9]|1[0-9]|2[0-5]' | sed 's/^0//')
D := $(if $(N),$(shell printf '%02d' $(N)))

SRC_DIR := src/day$(D)
BIN := bin/day$(D)
INPUT := inputs/day$(D).txt
TEST_INPUT := test_inputs/day$(D).txt
# Optional: used for part 2 when its example differs from part 1.
TEST_INPUT_2 := test_inputs/day$(D)_part2.txt

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
DEPS := $(SOURCES) $(wildcard $(SRC_DIR)/*.hpp include/*.hpp) compile_flags.txt

# Runs binary $(1) on the test inputs, honouring PART.
define run_tests
@echo '== day $(D)'
@scripts/run_tests.sh $(1) $(D) $(or $(PART),1 2)
endef

.DEFAULT_GOAL := help
.PHONY: help new input paste open build test test1 test2 run run1 run2 debug clean check-day check-part check-src

help:
	@echo 'Advent of Code $(YEAR)'
	@echo
	@echo '  make new            create the next day (and download its input if .session is set)'
	@echo '  make open           open the puzzle page'
	@echo '  make paste          save the clipboard as the test input'
	@echo '  make paste PART=2   save the clipboard as a separate part 2 test input'
	@echo '  make paste NAME=x EXPECT="16 -"  save an extra example with its answers'
	@echo '  make test1 / test2  check part 1 / 2 on the test inputs'
	@echo '  make run1 / run2    run part 1 / 2 on the full input'
	@echo '  make test / run     run both parts'
	@echo '  make debug          test input with address and UB sanitizers (takes PART)'
	@echo '  make input          download the full input'
	@echo '  make build          compile only'
	@echo '  make clean          remove binaries'
	@echo
	@echo 'Add DAY=n to pick a day. Current default: $(or $(LATEST),none yet)'

check-day:
	@if [ -z '$(DAY)' ]; then echo 'No days yet. Start with: make new'; exit 1; fi
	@if [ -z '$(N)' ]; then echo "Invalid DAY '$(DAY)', expected 1-25"; exit 1; fi

check-part:
	@case '$(PART)' in ''|1|2) ;; *) echo "Invalid PART '$(PART)', expected 1 or 2"; exit 1 ;; esac

check-src: check-day
	@if [ ! -f $(SRC_DIR)/main.cpp ]; then echo '$(SRC_DIR) does not exist. Create it with: make new DAY=$(N)'; exit 1; fi

new: check-day
	@if [ -e $(SRC_DIR)/main.cpp ]; then echo '$(SRC_DIR)/main.cpp already exists'; exit 1; fi
	@mkdir -p $(SRC_DIR) test_inputs inputs
	@cp templates/main.cpp $(SRC_DIR)/main.cpp
	@touch $(TEST_INPUT)
	@echo 'Created $(SRC_DIR)/main.cpp and $(TEST_INPUT)'
	@scripts/fetch_input.sh $(YEAR) $(N) $(INPUT) || echo 'Input not downloaded. Retry later with: make input DAY=$(N)'

input: check-day
	@scripts/fetch_input.sh $(YEAR) $(N) $(INPUT)

# NAME=x adds an extra example. EXPECT="<part 1> <part 2>" records the answers.
# Refuses to overwrite a non-empty file unless FORCE=1.
paste: check-src check-part
	@case '$(NAME)' in *[!A-Za-z0-9_-]*) echo "Invalid NAME '$(NAME)'"; exit 1 ;; esac
	@file='$(if $(NAME),test_inputs/day$(D)/$(NAME).txt,$(if $(filter 2,$(PART)),$(TEST_INPUT_2),$(TEST_INPUT)))'; \
	if [ -s $$file ] && [ '$(FORCE)' != 1 ]; then echo "$$file is not empty. Add FORCE=1 to overwrite."; exit 1; fi; \
	mkdir -p $$(dirname $$file); pbpaste > $$file; \
	echo "Saved $$file:"; cat $$file; echo; \
	if [ -n '$(EXPECT)' ]; then echo '$(EXPECT)' > $${file%.txt}.expected; echo 'Expected: $(EXPECT)'; fi

open: check-day
	@open 'https://adventofcode.com/$(YEAR)/day/$(N)'

build: check-src $(BIN)

$(BIN): $(DEPS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(RELEASE_FLAGS) $(SOURCES) -o $@

$(BIN)-debug: $(DEPS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(SOURCES) -o $@

test: check-part build
	$(call run_tests,./$(BIN))

debug: check-part check-src $(BIN)-debug
	$(call run_tests,./$(BIN)-debug)

run: check-part build
	@if [ ! -s $(INPUT) ]; then scripts/fetch_input.sh $(YEAR) $(N) $(INPUT); fi
	@echo '== day $(D), $(INPUT)'
	@./$(BIN) $(INPUT) $(PART)

test1:
	@$(MAKE) --no-print-directory test PART=1
test2:
	@$(MAKE) --no-print-directory test PART=2
run1:
	@$(MAKE) --no-print-directory run PART=1
run2:
	@$(MAKE) --no-print-directory run PART=2

clean:
	rm -rf bin

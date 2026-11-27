CC      = cc
CFLAGS  = -std=c11 -D_DEFAULT_SOURCE -Wall -Wextra -O2
LDLIBS  = -pthread

BIN     = bin
TARGETS = $(BIN)/collatz $(BIN)/collatz_shm $(BIN)/filecopy \
          $(BIN)/mtsort $(BIN)/pi_mc $(BIN)/pi_ml

all: $(TARGETS)

$(BIN)/%: process/%.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

$(BIN)/%: threads/%.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

$(BIN)/%: sync/%.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

$(BIN):
	mkdir -p $(BIN)

clean:
	rm -rf $(BIN)

.PHONY: all clean

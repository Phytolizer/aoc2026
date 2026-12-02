.PHONY: all
all: day01

day01: day01/main

LDFLAGS += -Lcommon -lcommon

common/libcommon.a: common/fileutil.o
	$(AR) rcs $@ $^

day01/main: day01/main.o common/libcommon.a
	$(LINK.o) $^ -o $@

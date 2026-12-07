#     //\\                                                                   #
#    // o\\                                                                  #
#    //o \\                                                                  #
#   //o o \\                                                                 #
#   //o o \\                                                                 #
#  //    o \\                                                                #
#     //\\                                                                   #

CXX      ?= g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic

SRCS := $(wildcard src/*.cpp)
BINS := $(patsubst src/%.cpp,build/%,$(SRCS))

all: $(BINS)

build/%: src/%.cpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

build:
	mkdir -p build

run-%: build/%
	./$< inputs/$*.txt

test-%-1: build/%
	@set -e; for f in $(wildcard inputs/test-$*-1*.txt); do \
		cat $$f; \
		./$< $$f; \
		echo ""; \
	done

test-%-2: build/%
	@set -e; for f in $(wildcard inputs/test-$*-2*.txt); do \
		cat $$f; \
		./$< $$f; \
		echo ""; \
	done

xmastree: build/xmastree
	./$<

clean:
	rm -rf build

.PHONY: all clean

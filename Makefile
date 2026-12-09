#     //\\                                                                   #
#    // o\\                                                                  #
#    //o \\                                                                  #
#   //o o \\                                                                 #
#   //o o \\                                                                 #
#  //    o \\                                                                #
#     //\\                                                                   #

CXX      ?= g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic

EIGEN_CFLAGS := $(shell pkg-config --cflags eigen3 2>/dev/null)
ifeq ($(EIGEN_CFLAGS),)
  $(error Eigen not found. Install it, e.g. 'sudo apt install libeigen3-dev' or 'brew install eigen')
endif

CXXFLAGS += $(EIGEN_CFLAGS)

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

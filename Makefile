# From a fresh checkout to a verified build: `make`.
# Sets up the venv and toolchain when missing (tools/setup.sh), writes build.ninja
# (tools/gen_ninja.py) and runs ninja, which links the image and checks its SHA-1.

.PHONY: all setup clean

# one sentinel: tools/setup.sh makes the venv and the toolchain in one run
all: tools/cc/binutils-2.10-ee/bin/ld
	.venv/bin/python tools/gen_ninja.py
	.venv/bin/ninja

tools/cc/binutils-2.10-ee/bin/ld:
	tools/setup.sh

setup:
	tools/setup.sh

clean:
	rm -rf build build.ninja

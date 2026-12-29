CC ?= cc
CECC ?= arm-mingw32ce-gcc
CESTRIP ?= arm-mingw32ce-strip
CEOBJDUMP ?= arm-mingw32ce-objdump
CFLAGS := -O2 -Wall -Wextra -Werror
IMAGE := ghcr.io/enlyze/windows-ce-build-environment-arm@sha256:22ea23d697accaab2b98fb12d81ccc1faade90f9fe490f554ae7c5c194dfe27c
.PHONY: test native container clean
test:
	mkdir -p build
	$(CC) $(CFLAGS) -Itests src/hello.c tests/test_hello.c -o build/test_hello
	./build/test_hello
	python3 -m unittest discover -s tests -p 'test_pe.py'
native:
	mkdir -p build
	$(CECC) $(CFLAGS) -DUNICODE -D_UNICODE -o build/hello.exe src/hello.c
	$(CESTRIP) build/hello.exe
	$(CEOBJDUMP) -p build/hello.exe > build/hello-pe.txt
container:
	mkdir -p build
	docker run --rm -v "$(CURDIR):/work" -w /work $(IMAGE) make native
	python3 tools/verify_pe.py build/hello.exe build/hello-pe.txt
clean:
	rm -rf build

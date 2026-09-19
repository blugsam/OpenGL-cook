.PHONY: docker-image configure build run clean-cache clean

IMAGE := blugsam-engine-mingw
DOCKER_CCACHE := -e CCACHE_DIR=/ccache -e CCACHE_MAXSIZE=50G -v blugsam-engine:/ccache
EXECUTABLE := engine.exe

docker-image:
	docker build -t $(IMAGE) .

configure:
	docker run --rm \
		-u $(shell id -u):$(shell id -g) \
		-v "$(PWD)":"$(PWD)" \
		-w "$(PWD)" $(DOCKER_CCACHE) $(IMAGE) \
		cmake -B build -DCMAKE_TOOLCHAIN_FILE=mingw-toolchain.cmake -G "Ninja Multi-Config"

build:
	docker run --rm \
		-u $(shell id -u):$(shell id -g) \
		-v "$(PWD)":"$(PWD)" \
		-w "$(PWD)" $(DOCKER_CACHE) $(IMAGE) \
		cmake --build build --config Debug

run: build
	./build/src/Debug/$(EXECUTABLE)

clean-cache:
	docker run --rm -v blugsam-engine:/ccache $(IMAGE) ccache --clear

clean:
	rm -rf build

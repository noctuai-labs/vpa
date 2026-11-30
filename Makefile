CURRENT_DIR:=$(shell realpath .)
SOURCES_DIR:=$(shell realpath ./sources)
DEV_IMAGE=nct-vpa-cpp-dev
VPA_PROMETHEUS_PORT=9876

clean:
	rm -rf sources/build/*

build:
	mkdir -p sources/build && \
	cd sources/build && \
	cmake .. && \
	make -j$(nproc)


install: build
	cd sources/build && \
	make install

format_vpa_code:
	find ./sources/plugins/ ./sources/libs/ ./sources/apps/ -regextype posix-extended -regex '.*\.(h|hpp|cpp)' \
	| xargs clang-format -i --style=file

check_format:
	find ./sources/plugins/ ./sources/libs/ ./sources/apps/ -regextype posix-extended -regex '.*\.(h|hpp|cpp)' \
	| xargs clang-format -i --dry-run --style=file

run_devel_container:
	xhost +
	docker run \
	--gpus=all \
	--rm \
	-it \
	--entrypoint "bash" \
	--name nct-vpa-dev \
	--network standalone-deployment_default \
    -p 8888:8888 \
	-p 8188:8188 \
    -p 22:22 \
	-p ${VPA_PROMETHEUS_PORT}:${VPA_PROMETHEUS_PORT} \
	-v ${CURRENT_DIR}:/workspace \
	-v /tmp/.X11-unix:/tmp/.X11-unix \
	-v ${CURRENT_DIR}/.engine-cache:/etc/noctuai/engine_cache/ \
	-v ${CURRENT_DIR}/runtime/.install_mount:/opt/noctuai \
	-v ${CURRENT_DIR}/.crash:/tmp/core/ \
	-v ${CURRENT_DIR}/output:/workspace/output \
	--env-file ${CURRENT_DIR}/sources/.local_config/mlflow.env \
	--env-file ${CURRENT_DIR}/sources/.local_config/analytics.env \
	-e VPA_PROMETHEUS_PORT=${VPA_PROMETHEUS_PORT} \
	-e VPA_ONE_APP=no \
	-e MAKE_THREADS=16 \
	-e DISPLAY=${DISPLAY} \
	${DEV_IMAGE}



build_release_jenkins:
	docker run \
	--gpus=all \
	--rm \
	-v ${CURRENT_DIR}:/workspace \
	-v ${CURRENT_DIR}/runtime/.install_mount:/opt/noctuai \
	-v /home/jenkins/workspace/.cpm-cache/:/data/.cpm-cache \
	--workdir /workspace/sources/ \
	-e CPM_SOURCE_CACHE=/data/.cpm-cache \
	-e MAKE_THREADS=16 \
	--env-file ${CURRENT_DIR}/sources/.local_config/mlflow.env \
	--entrypoint "" \
	${DEV_IMAGE} \
	bash install_release.sh

test_jenkins:
	docker run \
	--gpus=all \
	--rm \
	-v ${CURRENT_DIR}:/workspace/ \
	-v ${CURRENT_DIR}/runtime/.install_mount:/opt/noctuai \
	-v /home/jenkins/workspace/.engine-cache:/etc/noctuai/engine_cache/ \
	--workdir /workspace/sources/build \
	--entrypoint "" \
	${DEV_IMAGE} \
	make test

linter_check_jenkins:
	docker run \
	--gpus=all \
	--rm \
	-v ${CURRENT_DIR}:/workspace/ \
	-e CPM_SOURCE_CACHE=/data/.cpm-cache \
	-v /home/jenkins/workspace/.cpm-cache/:/data/.cpm-cache \
	--workdir /workspace/sources/ \
	--entrypoint "" \
	-e MAKE_THREADS=16 \
	${DEV_IMAGE} \
	bash linter_check.sh
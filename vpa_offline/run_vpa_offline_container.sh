CURRENT_DIR=`realpath .`

docker run \
	--gpus=all \
	--rm \
	-it \
	--entrypoint "bash" \
	--name nct-vpa-offline \
	-v ${CURRENT_DIR}:/workspace \
	-v ${CURRENT_DIR}/.engine-cache:/etc/noctuai/engine_cache/ \
	-v ${CURRENT_DIR}/output:/workspace/output \
	--env-file ${CURRENT_DIR}/vpa_offline.env \
	$1
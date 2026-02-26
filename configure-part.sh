#!/bin/bash
CA_COMMON__CONFIGURE_OPTS="--hsm"
CA_COMMON__CONFIGURE_OPTS+=" --conan-profile ${HSM__CONAN_PROFILE_NAME}"

if [[ ${HSM__SVACE_BUILD} == 1 ]]; then
	CA_COMMON__CONFIGURE_OPTS+=" --svace --svace-bin ${HSM__SVACE_BIN}"
fi
if [[ ${BUILD_TYPE} == "debug" ]]; then
	CA_COMMON__CONFIGURE_OPTS+=" --debug"
fi

HSM__FILES_TO_DEPLOY+=("${CA_COMMON__BUNDLE_DIR}/${CA_COMMON__NAME}.${HSM__CONAN_PROFILE_NAME}.conan.lock")

"${CA_COMMON__SRC_DIR}/configure" ${CA_COMMON__CONFIGURE_OPTS} > /dev/null || exit 1


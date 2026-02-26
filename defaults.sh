#!/bin/bash
CA_COMMON__NAME=ca_common
CA_COMMON__BUNDLE_DIR="${TOPDIR}/${MODULE_NAME}"
CA_COMMON__SRC_DIR="${CA_COMMON__BUNDLE_DIR}/${CA_COMMON__NAME}"
CA_COMMON__RESULT_DIR="${CA_COMMON__BUNDLE_DIR}/_result"

HSM__FILES_TO_DEPLOY+=("${CA_COMMON__RESULT_DIR}/ca-common-debug.tgz" \
                       "${CA_COMMON__RESULT_DIR}/${CA_COMMON__NAME}.conaninfo.txt" \
                       "${CA_COMMON__BUNDLE_DIR}/${CA_COMMON__NAME}.resolved.conan.lock")


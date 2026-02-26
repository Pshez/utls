#!/bin/bash

# Output will follow to Make.defs

cat << EOF >> ${MAKE_DEFS_FILE}

#### ${MODULE_NAME}/makedefs-part.sh ####
CA_COMMON__BUNDLE_DIR                  = ${CA_COMMON__BUNDLE_DIR}
CA_COMMON__SRC_DIR                     = ${CA_COMMON__SRC_DIR}
CA_COMMON__RESULT_DIR                  = ${CA_COMMON__RESULT_DIR}
CA_COMMON__INC_DIR                     = \$(CA_COMMON__SRC_DIR)/include
CA_COMMON__LIB_DIR                     = \$(CA_COMMON__RESULT_DIR)/lib
CA_COMMON__BIN_DIR                     = \$(CA_COMMON__RESULT_DIR)/bin


BUNDLES_LIST                            += bundles/${MODULE_NAME}.vab
##########################
EOF

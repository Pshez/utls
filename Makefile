TOPDIR ?= $(abspath $(CURDIR)/..)
include $(TOPDIR)/Make.defs
include Makefile.defs

.PHONY: prepare load build install finalize clean distclean

prepare::
	@$(call prepare_std_bundle)

load::
	$(MAKE) -C $(CA_COMMON__SRC_DIR) load \
		HSM__CONAN_LOCKFILE=$(HSM__CONAN_LOCKFILE) \
		HSM__CONANFILE=$(HSM__CONANFILE)

build::
	$(MAKE) -C $(CA_COMMON__SRC_DIR) build

install:: install-directories
	tar czf "$(CA_COMMON__RESULT_DIR)/ca-common-debug.tgz" \
		-C "$(CA_COMMON__RESULT_DIR)" lib bin

	install -m 644 "$(CA_COMMON__LIB_DIR)/libca_common.so" "$(BUNDLE_ROOT)/$(HSM__LIB_DIR)"
	chown $(HSM__USER_ID):$(HSM__GROUP_ID) "$(BUNDLE_ROOT)/$(HSM__LIB_DIR)/libca_common.so"

finalize::
	@$(call finalize_vabfs)
	@$(call create_vab_image,bundles)

clean::
	$(MAKE) -C $(CA_COMMON__SRC_DIR) clean

distclean::
	$(MAKE) -C $(CA_COMMON__SRC_DIR) distclean
	$(call distclean_local_parts)
# Copyright InfoTeCS. All rights reserved.
.PHONY: prepare load build clean distclean \
		build-ca-common svace-build-ca-common \
		doc doc-clean gen-html update-Doxygen prepare-Doxyfile

include Makefile.tools
include Makefile.vars


ifeq ($(CONFIG_HSM_INTEGRATED), 1)

include Makefile.hsm

else

include Makefile.standalone

endif

load: $(BUILD_DIR)/conan.lock

ifeq ($(CONFIG_SVACE_BUILD),1)
build: svace-build-ca-common
else
build: build-ca-common
endif


$(BUILD_DIR)/conan.lock: $(CONAN_RESOLVED_LOCK)
	@echo "Installing and building $(COMPONENT_NAME) requirements..."
	mkdir -p "$(BUILD_DIR)"
	cd $(BUILD_DIR) && conan install $(CONANFILE) \
		$(CONAN_BUILD_POLICY) \
		--lockfile=$(CONAN_RESOLVED_LOCK)

distclean: clean
	rm -rf $(CA_COMMON_DIR)/*.log $(CA_COMMON_DIR)/Doxyfile*
	rm -rf $(CONAN_LOCK) $(ROOT_DIR)/Makefile.conf

svace-build-ca-common:
	@echo "Svace build initialize..."
	mkdir -p $(SVACE_REPORTS_DIR)
	$(CONFIG_SVACE_BIN) init $(SVACE_REPORTS_DIR)

	@echo "Building $(COMPONENT_NAME) with svace..."
	cp $(ROOT_DIR)/svace.ignore $(SVACE_REPORTS_DIR)/.svace-dir/
	$(CONFIG_SVACE_BIN) build --svace-dir $(SVACE_REPORTS_DIR) $(MAKE) build-ca-common
	
	@echo "Build data archiving..."
	python3 -m zipfile -c $(SVACE_REPORTS_DIR)/.svace-dir.zip $(SVACE_REPORTS_DIR)/.svace-dir/*

build-ca-common: $(BUILD_DIR)/conan.lock
	@echo "Building $(COMPONENT_NAME)..."
	cd $(BUILD_DIR) && conan build $(CONANFILE)
	cd $(BUILD_DIR) && conan package $(CONANFILE) --package-folder=$(CONAN_PACKAGE_DIR)
	cp $(BUILD_DIR)/conaninfo.txt $(CONAN_PACKAGE_DIR)/$(COMPONENT_NAME).conaninfo.txt 


# Сборка документации
doc: gen-html
	@echo "Doxygen report -> $(CONFIG_DOC_DIR)/html"

doc-clean:
	rm -rf $(CONFIG_DOC_DIR)

gen-html: update-Doxygen
	$(DOXYGEN) $(CONFIG_ROOT_DIR)/$(DOXYFILE)

update-Doxygen: prepare-Doxyfile
	mkdir -p $(CONFIG_DOC_DIR)
	$(DOXYGEN) -u $(CONFIG_ROOT_DIR)/$(DOXYFILE)

prepare-Doxyfile:
	cp -f $(CONFIG_FILES_DIR)/$(DOXYFILE) $(CONFIG_ROOT_DIR)/$(DOXYFILE)
	sed 's!\(^OUTPUT_DIRECTORY\s*=\s*\)\(.*\)!\1$(CONFIG_DOC_DIR)!g' -i $(CONFIG_ROOT_DIR)/$(DOXYFILE)
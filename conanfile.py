#!/usr/bin/env python
"""Conan‑рецепт сборки библиотеки Utils."""

import functools
import os
import conans.tools


class ConanUtils(conans.ConanFile):
    """Рецепт сборки CA COMMON."""
    name = "ca_common"
    author = "InfoTeCS"
    license = "InfoTeCS"
    url = "https://tfs.infotecs.ru/tfs/infotecstc1/PRG_PKI/_git/r730_ca_common"
    description = (
        "Набор вспомогательных функций"
    )
    generators = "cmake", "cmake_find_package"
    settings = "os", "compiler", "arch", "build_type"

    options = {
        "build_tests": [True, False],
        "run_tests":   [True, False],
        "dev_import_all_so":  [True, False],
        "dev_import_all_bin": [True, False],
    }
    default_options = {
        "build_tests":       False,
        "run_tests":        False,
        "dev_import_all_so":  False,
        "dev_import_all_bin": False,
    }
    exports_sources = (
        "CMakeLists.txt",
        "ca_common/*",
        "!ca_common/Makefile*",
        "!ca_common/configure",
    )
    base_version = "1.0.0"
    default_user = "ca_common"
    requires = (
        "soft_token/[]@DEPCrypto_R583/release_5_6_x",
        "openssl/[,include_prerelease = True]@DEPCrypto_R584/OPENSSL_1_1_1_rev_5_6",
        "openssl_engines_gost/[]@DEPCrypto_R584/release_5_6_x",
        "hsm_pkcs11/[,include_prerelease = True]@hsm/develop",
        "nlohmann_json/[,include_prerelease = True]@platform-1.6/fast",
        "spdlog/[,include_prerelease = True]@platform-1.6/fast",
        "fmt/[,include_prerelease = True]@platform-1.6/fast",
    )

    def requirements(self) -> None:
        """Настроить зависимости на основании параметров сборки.
        Вызывается на conan lock и conan install.
        """

        self.requires.add(
            "boost/[~1.81.0, include_prerelease = True]@platform-1.6/fast"
        )

        if self.options.build_tests:
            self.requires.add("gtest/[,include_prerelease = True]@platform-1.6/fast")

    def set_version(self) -> None:
        """Определить версию компонента.

        Вызывается в большинстве используемых команд.
        """
        dev_build_counter = os.getenv("CA_COMMON_DEV_BUILD_COUNTER")
        if dev_build_counter:
            self.version = f"{self.base_version}-dev{dev_build_counter}"
        else:
            self.version = self.base_version

    @functools.cached_property
    def default_channel(self) -> str:
        """Канал по умолчанию.

        Определяется из имени тега, ветки или хеш-коммита.
        Вызывается при получении информации о пакете (в т.ч. в conan inspect).
        """

        git = conans.tools.Git(self.recipe_folder)
        channel = git.get_tag()
        if channel is None:
            channel = git.get_branch()
        if "HEAD (no branch)" in channel:
            channel = git.get_revision()
        return channel.replace("/", ".")[:50]

    def configure(self) -> None:
        """Настроить параметры сборки.

        Вызывается из conan lock и conan install.
        """

    def imports(self) -> None:
        """Скопировать результаты сборки зависимостей в каталог сборки.
        Вызывается на conan install.
        """
        if self.options.dev_import_all_bin:
            self.copy("*", src="bin", dst="deps/bin")
        if self.options.dev_import_all_so:
            self.copy("*.so*", src="lib", dst="deps/lib")

    def build(self) -> None:
        """Собрать компонент (и запустить тесты при необходимости).

        Вызывается на conan build.
        """
        self._cmake.build()
        if self.options.run_tests:
            self._cmake.test()

    def package(self):
        """Создать пакет.
        Вызывается на
            - conan package
            - conan export (если не указан --package-folder)
        """
        self._cmake.install()
        # if self.options.build_tests:
        #    ...

    def package_info(self) -> None:
        """Информация о пакете."""
        self.cpp_info.libs = ["libca_common"]
        # self.cpp_info.includedirs = ["include"]

        # if self.options.build_tests:
            # self.cpp_info.bindirs = ["tests"]

    @functools.cached_property
    def _cmake(self) -> conans.CMake:
        """Настроенный экземпляр conans.CMake."""
        cmake = conans.CMake(self)
        # cmake = conans.CMake(self, source_folder=os.path.join(self.source_folder, "ca_common"))
        cmake.definitions["CMAKE_TESTING_ENABLED"] = "ON" if self.options.build_tests else "OFF"
        cmake.definitions["VERSION"] = self.version.replace("-", ".")
        cmake.configure()
        return cmake
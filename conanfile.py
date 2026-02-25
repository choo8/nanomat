from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout


class NanomatRecipe(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps"

    def requirements(self):
        self.requires("gtest/1.17.0")
        self.requires("benchmark/1.9.4")

    def layout(self):
        self.san = self.conf.get("user.build:sanitizer", default="none")
        self.folders.build_folder_vars=[
            "settings.compiler",
            "settings.compiler.version",
            "settings.build_type",
            "self.san"
        ]
        cmake_layout(self)
    
    def generate(self):
        tc = CMakeToolchain(self)

        san = self.conf.get("user.build:sanitizer", default="none")

        if san == "asan":
            tc.variables["USE_ASAN"] = "ON"
        elif san == "ubsan":
            tc.variables["USE_UBSAN"] = "ON"

        tc.generate()
# Makefile for OwnProjects (macOS): GLFW + GLAD (deps/glad/gl.h) + OpenGL 3.3 Core.
#
# Run from this directory (OwnProjects). Paths are kept relative so GNU Make works when the
# tree lives under directories whose names contain spaces.
#
# Architecture: defaults to the host CPU (uname -m), e.g. arm64 or x86_64. Override, e.g.:
#   make ARCH=x86_64
# GLFW is built with the same CMAKE_OSX_ARCHITECTURES value.
#
# Note: hw0-glfw, Project_02, and Project_03 build shader/texture paths with Windows-style
# separators in the .cpp sources; on macOS those runs may fail to find assets until those
# paths are adjusted in code. Project_00 / Project_01 are self-contained.
#
# =============================================================================
# ADDING A NEW PROJECT — edit these places (search for "NEW PROJECT" below):
#   1) PROJECTS          — add the OUTPUT binary name (what goes in bin/)
#   2) .PHONY line       — add run-<binary_name> if you want "make run-..."
#   3) Build rule        — copy a block in "Per-app build rules"; set folder, .cpp, -I, -o
#   4) run-<name> rule   — optional; set cd folder and path to bin/<binary_name>
#   clean / clean-all    — no change (they use PROJECTS automatically)
# =============================================================================

GLFW_ROOT       := ..
BUILD_DIR       := $(GLFW_ROOT)/build-ownprojects-make
GLFW_STATIC     := $(BUILD_DIR)/src/libglfw3.a

ARCH            ?= $(shell uname -m)
UNAME_S         := $(shell uname -s)

BIN_DIR         := bin
CXX             ?= clang++
CXXFLAGS        := -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter

# Includes every app gets (GLFW headers + glad + linmath in deps). Add more only per-app.
INCLUDES_BASE   := -I$(GLFW_ROOT)/include -I$(GLFW_ROOT)/deps

# macOS: match executable arch to GLFW static library
ifeq ($(UNAME_S),Darwin)
  ARCHFLAGS     := -arch $(ARCH)
  CMAKE_ARCH    := -DCMAKE_OSX_ARCHITECTURES=$(ARCH)
  FRAMEWORKS    := -framework OpenGL -framework Cocoa -framework IOKit -framework CoreFoundation
else
  $(error This Makefile is set up for macOS only. UNAME_S=$(UNAME_S))
endif

CMAKE_FLAGS     := -S $(GLFW_ROOT) -B $(BUILD_DIR) \
	-DGLFW_BUILD_TESTS=OFF \
	-DGLFW_BUILD_EXAMPLES=OFF \
	-DGLFW_BUILD_DOCS=OFF \
	-DBUILD_SHARED_LIBS=OFF \
	-DGLFW_OWN_Projects=OFF \
	$(CMAKE_ARCH)

APP_LDFLAGS     := $(GLFW_STATIC) $(FRAMEWORKS)

# --- NEW PROJECT (1/4): list every built executable name (no .cpp; this is bin/<name>) ---
PROJECTS        := project_00 project_01 project_02 project_03 hw0_glfw project_04 project_05 project_06 project_07 project_08 project_09

# --- NEW PROJECT (2/4): add "run-<same_name_as_in_PROJECTS>" to .PHONY so "make run-..." works ---
.PHONY: all glfw clean clean-all help \
	run-project_00 run-project_01 run-project_02 run-project_03 run-hw0_glfw run-project_04 run-project_05 run-project_06 run-project_07 run-project_08 run-project_09

all: $(PROJECTS:%=$(BIN_DIR)/%)

help:
	@echo "Targets:"
	@echo "  all              Build GLFW (if needed) and all demos into $(BIN_DIR)/"
	@echo "  glfw             Configure and build static libglfw3.a only"
	@echo "  run-<name>       Run $(BIN_DIR)/<name> (e.g. make run-project_00)"
	@echo "  clean            Remove built executables"
	@echo "  clean-all        Remove executables and $(BUILD_DIR)"
	@echo "Variables: ARCH=$(ARCH)  CXX=$(CXX)  (run from OwnProjects; GLFW_ROOT=$(GLFW_ROOT))"

#---------------------------------------------------------------------------
# GLFW static library (CMake)
#---------------------------------------------------------------------------
$(GLFW_STATIC):
	cmake $(CMAKE_FLAGS)
	+cmake --build $(BUILD_DIR) --target glfw --parallel

glfw: $(GLFW_STATIC)

#---------------------------------------------------------------------------
# Per-app build rules — NEW PROJECT (3/4): copy one pattern and fill in:
#
#   $(BIN_DIR)/<OUTPUT_NAME>     ← must match a name listed in PROJECTS above
#   Prerequisites:
#     <Folder>/<file>.cpp        ← one or more source files (first can be main)
#     $(GLFW_STATIC) | $(BIN_DIR)  ← keep as-is
#   Recipe:
#     -I<Folder>                 ← add if you #include "local.h" from that folder
#     -I$(GLFW_ROOT)/deps/glm    ← only if you use GLM
#     list every .cpp again       ← if more than one (see hw0_glfw example)
#     -o $@                       ← keep (writes bin/<OUTPUT_NAME>)
#
# GLAD: use #define GLAD_GL_IMPLEMENTATION + <glad/gl.h> in one .cpp (do not compile glad.c)
#---------------------------------------------------------------------------

# Single main.cpp, headers only from ../include + ../deps
$(BIN_DIR)/project_00: Project_00/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_01: Project_01/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		$< $(APP_LDFLAGS) -o $@

# Single main.cpp + extra -I for headers inside the project folder (e.g. learnopengl/*.h)
$(BIN_DIR)/project_02: Project_02/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_02 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_03: Project_03/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_03 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_04: Project_04/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_04 \
		$< $(APP_LDFLAGS) -o $@

# Several .cpp files + extra includes — repeat each path in prerequisites AND in the compile line
$(BIN_DIR)/project_05: Project_05/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_05 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_06: Project_06/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_06 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_07: Project_07/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_07 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_08: Project_08/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_08 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/project_09: Project_09/main.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-IProject_09 \
		$< $(APP_LDFLAGS) -o $@

$(BIN_DIR)/hw0_glfw: hw0-glfw/hw0_glfw.cpp hw0-glfw/shaders.cpp $(GLFW_STATIC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(ARCHFLAGS) $(INCLUDES_BASE) \
		-Ihw0-glfw -I$(GLFW_ROOT)/deps/glm \
		hw0-glfw/hw0_glfw.cpp hw0-glfw/shaders.cpp \
		$(APP_LDFLAGS) -o $@

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

#---------------------------------------------------------------------------
# Run targets — NEW PROJECT (4/4): optional; duplicate pattern:
#   run-<OUTPUT_NAME>: $(BIN_DIR)/<OUTPUT_NAME>
#       cd "$(CURDIR)/<Folder>" && "$(CURDIR)/$(BIN_DIR)/<OUTPUT_NAME>"
# Use the same <Folder> as on disk (where assets / cwd matter).
#---------------------------------------------------------------------------
run-project_00: $(BIN_DIR)/project_00
	cd "$(CURDIR)/Project_00" && "$(CURDIR)/$(BIN_DIR)/project_00"

run-project_01: $(BIN_DIR)/project_01
	cd "$(CURDIR)/Project_01" && "$(CURDIR)/$(BIN_DIR)/project_01"

run-project_02: $(BIN_DIR)/project_02
	cd "$(CURDIR)/Project_02" && "$(CURDIR)/$(BIN_DIR)/project_02"

run-project_03: $(BIN_DIR)/project_03
	cd "$(CURDIR)/Project_03" && "$(CURDIR)/$(BIN_DIR)/project_03"

run-project_05: $(BIN_DIR)/project_05
	cd "$(CURDIR)/Project_05" && "$(CURDIR)/$(BIN_DIR)/project_05"

run-project_06: $(BIN_DIR)/project_06
	cd "$(CURDIR)/Project_06" && "$(CURDIR)/$(BIN_DIR)/project_06"

run-project_07: $(BIN_DIR)/project_07
	cd "$(CURDIR)/Project_07" && "$(CURDIR)/$(BIN_DIR)/project_07"

run-project_08: $(BIN_DIR)/project_08
	cd "$(CURDIR)/Project_08" && "$(CURDIR)/$(BIN_DIR)/project_08"

run-project_09: $(BIN_DIR)/project_09
	cd "$(CURDIR)/Project_09" && "$(CURDIR)/$(BIN_DIR)/project_09"

run-hw0_glfw: $(BIN_DIR)/hw0_glfw
	cd "$(CURDIR)/hw0-glfw" && "$(CURDIR)/$(BIN_DIR)/hw0_glfw"

run-project_04: $(BIN_DIR)/project_04
	cd "$(CURDIR)/Project_04" && "$(CURDIR)/$(BIN_DIR)/project_04"

#---------------------------------------------------------------------------
# clean removes bin/<name> for every name in PROJECTS — no edit needed for new projects
#---------------------------------------------------------------------------
clean:
	rm -f $(PROJECTS:%=$(BIN_DIR)/%)

clean-all: clean
	rm -rf $(BUILD_DIR)

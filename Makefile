# AutoEstoque - build do produto (executavel + 3 componentes dinamicos) e dos testes.
#
#   make            compila bin/autoestoque e as 3 bibliotecas (ae_dados, ae_negocio, ae_apresentacao)
#   make test       roda testes unitarios, funcionais e de aceitacao BDD
#   make unit | funcional | bdd
#   make docs       gera a documentacao Doxygen em doc/html (requer doxygen)
#   make clean
#
# Linux/macOS: libae_*.so  |  Windows (MinGW/MSYS2): ae_*.dll  (todos em bin/)

CXX ?= g++
CC  ?= gcc
BIN := bin
OBJ := $(BIN)/obj

CPPFLAGS ?= -Iinclude -Isrc/negocio -Isrc/dados -Isrc/apresentacao -Isrc
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CFLAGS_SQLITE := -O2 -DSQLITE_THREADSAFE=1 -DSQLITE_OMIT_LOAD_EXTENSION -w

ifeq ($(OS),Windows_NT)
EXE   := .exe
SOEXT := .dll
SOPFX :=
LIBSYS :=
RPATH :=
PIC :=
implib = -Wl,--out-implib,$(BIN)/lib$(1).dll.a
else
EXE   :=
SOEXT := .so
SOPFX := lib
LIBSYS := -lpthread
RPATH := -Wl,-rpath,'$$ORIGIN'
PIC := -fPIC
implib =
endif

LIB_DADOS  := $(BIN)/$(SOPFX)ae_dados$(SOEXT)
LIB_NEG    := $(BIN)/$(SOPFX)ae_negocio$(SOEXT)
LIB_APRES  := $(BIN)/$(SOPFX)ae_apresentacao$(SOEXT)
LIBS_TODAS := -L$(BIN) -lae_apresentacao -lae_negocio -lae_dados
LIBS_ALL_DEP := $(LIB_DADOS) $(LIB_NEG) $(LIB_APRES)

SRC_DADOS := $(wildcard src/dados/*.cpp)
SRC_NEG   := $(wildcard src/negocio/*.cpp)
SRC_APRES := $(wildcard src/apresentacao/*.cpp)
SRC_DEMO  := $(wildcard src/demo/*.cpp)

OBJ_DADOS := $(patsubst src/dados/%.cpp,$(OBJ)/dados/%.o,$(SRC_DADOS)) $(OBJ)/dados/sqlite3.o
OBJ_NEG   := $(patsubst src/negocio/%.cpp,$(OBJ)/negocio/%.o,$(SRC_NEG))
OBJ_APRES := $(patsubst src/apresentacao/%.cpp,$(OBJ)/apresentacao/%.o,$(SRC_APRES))
OBJ_DEMO  := $(patsubst src/demo/%.cpp,$(OBJ)/demo/%.o,$(SRC_DEMO))
OBJ_MAIN  := $(OBJ)/main.o
OBJ_UNIT  := $(patsubst test/unit/%.cpp,$(OBJ)/unit/%.o,$(wildcard test/unit/*.cpp))
OBJ_FUNC  := $(patsubst test/funcional/%.cpp,$(OBJ)/funcional/%.o,$(wildcard test/funcional/*.cpp))
OBJ_BDD   := $(patsubst test/bdd/%.cpp,$(OBJ)/bdd/%.o,$(wildcard test/bdd/*.cpp))

.PHONY: all test unit funcional bdd docs clean
all: $(BIN)/autoestoque$(EXE)

$(OBJ)/dados $(OBJ)/negocio $(OBJ)/apresentacao $(OBJ)/demo $(OBJ)/unit $(OBJ)/funcional $(OBJ)/bdd:
	mkdir -p $@

# ---- componentes dinamicos -------------------------------------------------
$(OBJ)/dados/sqlite3.o: third_party/sqlite/sqlite3.c | $(OBJ)/dados
	$(CC) $(CFLAGS_SQLITE) $(PIC) -c $< -o $@

$(OBJ)/dados/%.o: src/dados/%.cpp | $(OBJ)/dados
	$(CXX) $(CPPFLAGS) -Ithird_party/sqlite -DAE_CONSTRUINDO_DADOS $(CXXFLAGS) $(PIC) -MMD -MP -c $< -o $@

$(OBJ)/negocio/%.o: src/negocio/%.cpp | $(OBJ)/negocio
	$(CXX) $(CPPFLAGS) -DAE_CONSTRUINDO_NEGOCIO $(CXXFLAGS) $(PIC) -MMD -MP -c $< -o $@

$(OBJ)/apresentacao/%.o: src/apresentacao/%.cpp | $(OBJ)/apresentacao
	$(CXX) $(CPPFLAGS) -DAE_CONSTRUINDO_APRESENTACAO $(CXXFLAGS) $(PIC) -MMD -MP -c $< -o $@

$(LIB_DADOS): $(OBJ_DADOS)
	$(CXX) -shared $^ -o $@ $(call implib,ae_dados) $(LIBSYS)

$(LIB_NEG): $(OBJ_NEG)
	$(CXX) -shared $^ -o $@ $(call implib,ae_negocio)

$(LIB_APRES): $(OBJ_APRES)
	$(CXX) -shared $^ -o $@ $(call implib,ae_apresentacao)

# ---- codigo de aplicacao (compilado junto de quem usa) --------------------
$(OBJ)/demo/%.o: src/demo/%.cpp | $(OBJ)/demo
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(OBJ)/main.o: src/main.cpp | $(OBJ)/demo
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BIN)/autoestoque$(EXE): $(OBJ_MAIN) $(LIBS_ALL_DEP)
	$(CXX) $(OBJ_MAIN) -o $@ $(LIBS_TODAS) $(RPATH)

# ---- testes ----------------------------------------------------------------
$(OBJ)/unit/%.o: test/unit/%.cpp | $(OBJ)/unit
	$(CXX) $(CPPFLAGS) -Itest/unit $(CXXFLAGS) -MMD -MP -c $< -o $@
$(OBJ)/funcional/%.o: test/funcional/%.cpp | $(OBJ)/funcional
	$(CXX) $(CPPFLAGS) -Itest/funcional $(CXXFLAGS) -MMD -MP -c $< -o $@
$(OBJ)/bdd/%.o: test/bdd/%.cpp | $(OBJ)/bdd
	$(CXX) $(CPPFLAGS) -Itest/bdd $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BIN)/testeUnitario$(EXE): $(OBJ_UNIT) $(OBJ_DEMO) $(LIBS_ALL_DEP)
	$(CXX) $(OBJ_UNIT) $(OBJ_DEMO) -o $@ $(LIBS_TODAS) $(RPATH)

$(BIN)/testeRegressivo$(EXE): $(OBJ_FUNC) $(LIBS_ALL_DEP)
	$(CXX) $(OBJ_FUNC) -o $@ $(LIBS_TODAS) $(RPATH)

$(BIN)/testeBdd$(EXE): $(OBJ_BDD) $(LIBS_ALL_DEP)
	$(CXX) $(OBJ_BDD) -o $@ $(LIBS_TODAS) $(RPATH)

unit: $(BIN)/testeUnitario$(EXE)
	./$(BIN)/testeUnitario$(EXE)

funcional: $(BIN)/testeRegressivo$(EXE)
	./$(BIN)/testeRegressivo$(EXE)

bdd: $(BIN)/testeBdd$(EXE)
	./$(BIN)/testeBdd$(EXE) test/bdd/features

test: unit funcional bdd

docs:
	doxygen Doxyfile

clean:
	rm -rf $(OBJ) $(BIN)/*.o $(BIN)/*.exe $(BIN)/*.dll $(BIN)/*.dll.a $(BIN)/*.so \
	       $(BIN)/autoestoque $(BIN)/testeRegressivo $(BIN)/testeUnitario $(BIN)/testeBdd

-include $(wildcard $(OBJ)/*/*.d) $(wildcard $(OBJ)/*.d)

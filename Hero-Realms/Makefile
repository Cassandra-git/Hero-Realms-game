# Compiler
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -MMD -MP -IgestionCartes -IgestionJeu -Iexceptions -Ienumerations

# Sources
SRC_HC := $(wildcard gestionCartes/*.cpp)
SRC_EX := $(wildcard exceptions/*.cpp)
SRC_GJ := $(wildcard gestionJeu/*.cpp)
SRC_MAIN := Main.cpp

# Objets et fichiers de dépendances
OBJ_HC := $(SRC_HC:.cpp=.o)
OBJ_EX := $(SRC_EX:.cpp=.o)
OBJ_GJ := $(SRC_GJ:.cpp=.o)
OBJ_MAIN := $(SRC_MAIN:.cpp=.o)
DEPS := $(OBJ_HC:.o=.d) $(OBJ_EX:.o=.d) $(OBJ_GJ:.o=.d) $(OBJ_MAIN:.o=.d)

# Compilation
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Linkage
Hero-Realms: $(OBJ_MAIN) $(OBJ_HC) $(OBJ_EX) $(OBJ_GJ)
	$(CXX) $^ -o $@

# Inclure automatiquement les dépendances (.d)
-include $(DEPS)

# Commandes utiles
.PHONY: run clean

clean:
	rm -f *.o */*.o *.d */*.d *~ *.core Hero-Realms
run: Hero-Realms
	./Hero-Realms


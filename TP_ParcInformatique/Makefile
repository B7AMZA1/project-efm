CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
SOURCES := Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp
OBJECTS := $(SOURCES:.cpp=.o)

.PHONY: all run clean
all: gestion_parc

gestion_parc: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: gestion_parc
	./gestion_parc

clean:
	$(RM) $(OBJECTS) $(OBJECTS:.o=.d) gestion_parc gestion_parc.exe

-include $(OBJECTS:.o=.d)

# =====================================================================
# MAKEFILE del Proyecto 3
#   make        -> compila solo lo que cambio y enlaza el programa
#   make clean  -> borra los .o, los .d y el ejecutable
# (En Windows con MinGW el comando se llama mingw32-make)
# =====================================================================

# Las ordenes de cada regla empiezan con > en vez de TAB
# (asi no se dana el archivo si el editor cambia los TAB por espacios)
.RECIPEPREFIX = >

# Compilador y opciones:
#   -I.        los #include se escriben desde la carpeta del proyecto
#   -MMD -MP   g++ anota de que .hpp depende cada .cpp (archivos .d)
#              para recompilar solo lo necesario cuando cambia un .hpp
CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I. -MMD -MP

# Todos los .cpp: main.cpp y los de cada carpeta de dominio
FUENTES      = main.cpp $(wildcard */*.cpp)
OBJETOS      = $(FUENTES:.cpp=.o)
DEPENDENCIAS = $(OBJETOS:.o=.d)

# Windows y Linux borran archivos con comandos distintos
ifeq ($(OS),Windows_NT)
    SHELL    = cmd.exe
    PROGRAMA = tallerMecanico.exe
    BORRAR   = del /Q /F $(subst /,\,$(OBJETOS) $(DEPENDENCIAS)) $(PROGRAMA) 2>nul
else
    PROGRAMA = tallerMecanico
    BORRAR   = rm -f $(OBJETOS) $(DEPENDENCIAS) $(PROGRAMA)
endif

# Regla principal: enlazar todos los .o en el programa
$(PROGRAMA): $(OBJETOS)
> $(CXX) $(OBJETOS) -o $(PROGRAMA)

# Cada .cpp se compila por separado a su propio .o
%.o: %.cpp
> $(CXX) $(CXXFLAGS) -c $< -o $@

# make clean
.PHONY: clean
clean:
> -$(BORRAR)

# Dependencias de los .hpp que genero g++ (si ya existen)
-include $(DEPENDENCIAS)
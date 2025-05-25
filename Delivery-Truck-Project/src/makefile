CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Executável final
TARGET = main

# Arquivos fonte, exceto main.cpp
SRCS = $(filter-out main.cpp, $(wildcard *.cpp)) ../data_structures/truck.cpp

# Objeto correspondente
OBJS = $(SRCS:.cpp=.o)

# Regra de compilação principal
$(TARGET): $(OBJS) main.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.cpp $(OBJS)

# Regra para compilar os .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpar
clean:
	rm -f $(OBJS) $(TARGET)
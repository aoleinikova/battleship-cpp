CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude

TARGET := battleship
OBJ_DIR := object

# Находим main.cpp в корне и все .cpp файлы во всех подпапках src/
SRCS := main.cpp $(shell find src -name '*.cpp')
# Превращаем пути вида src/model/Board.cpp в object/src/model/Board.o
OBJS := $(SRCS:%.cpp=$(OBJ_DIR)/%.o)

# Правило по умолчанию (запускается командой make)
all: $(TARGET)

# Линковка всех объектных файлов в итоговый исполняемый файл
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Компиляция каждого .cpp в .o с автоматическим созданием подпапок в object/
$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка собранных файлов (запускается командой make clean)
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean

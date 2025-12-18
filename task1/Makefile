# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -Iinclude
RELEASE_FLAGS = -O2
DEBUG_FLAGS = -O0 -g

# Пути
SRCDIR = src
INCDIR = include
OBJDIR = obj

# Исходники и объекты
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
TARGET = race_benchmark

# Цель по умолчанию — релиз
all: CXXFLAGS += $(RELEASE_FLAGS)
all: $(TARGET)

# Отладочная сборка
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

# Сборка исполняемого файла
$(TARGET): $(OBJECTS) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Компиляция .cpp → .o
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Создание папки obj/
$(OBJDIR):
	mkdir -p $@

# Очистка
clean:
	rm -rf $(OBJDIR) $(TARGET)

# Автоматические зависимости
-include $(OBJECTS:.o=.d)

$(OBJDIR)/%.d: $(SRCDIR)/%.cpp | $(OBJDIR)
	@$(CXX) $(CXXFLAGS) -MM $< -MF $@ -MT $(@:.d=.o)

.PHONY: all debug clean

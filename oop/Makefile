CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g -fsanitize=address

TARGET = game

SRCS = main.cpp Cell.cpp Robot.cpp GameField.cpp GameController.cpp Factory.cpp InputHandler.cpp \
       AreaStrike.cpp RangedStrike.cpp Heal.cpp Teleportation.cpp Burning.cpp Shield.cpp \
       Overload.cpp Slowdown.cpp HealthPotion.cpp EnergyPotion.cpp AttackBoost.cpp \
       FixedLevelGenerator.cpp EndlessLevelGenerator.cpp LevelGenerator.cpp GameMenu.cpp SaveManager.cpp \
	   VisualStyle.cpp FileVisualStyle.cpp DefaultVisualStyle.cpp DifficultySettings.cpp

OBJS = $(SRCS:.cpp=.o)

TEST_OBJS = $(filter-out main.o, $(OBJS)) tests_lab3.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o test_runner $(TEST_OBJS)
	./test_runner

clean:
	rm -f $(OBJS) tests_lab3.o $(TARGET) test_runner

.PHONY: all run test clean
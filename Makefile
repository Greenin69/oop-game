CC = g++
CFLAGS = -Wall
TARGET = game
OBJ_DIR = obj
OBJECTS = IOCore.o InputSys.o OutputSys.o GameCycle.o GameplayState.o Robot.o Tile.o Cursor.o Field.o 

all: obj_dir $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

obj_dir:
	 if [ ! -d $(OBJ_DIR) ]; then mkdir $(OBJ_DIR); fi

IOCore.o: io/IOCore.cpp io/IOCore.hpp io/InputSys.hpp io/OutputSys.hpp \
 io/../Field.hpp io/../Tile.hpp io/../Robot.hpp io/../Tile.hpp \
 io/../Cursor.hpp
	$(CC) $(CFLAGS) -c ./io/IOCore.cpp -o $(OBJ_DIR)/IOCore.o

InputSys.o: io/InputSys.cpp io/InputSys.hpp
	$(CC) $(CFLAGS) -c ./io/InputSys.cpp -o $(OBJ_DIR)/InputSys.o

OutputSys.o: io/OutputSys.cpp io/../Field.hpp io/../Tile.hpp \
 io/../Robot.hpp io/OutputSys.hpp io/../Tile.hpp io/../Cursor.hpp \
 io/esc_codes.hpp
	$(CC) $(CFLAGS) -c ./io/OutputSys.cpp -o $(OBJ_DIR)/OutputSys.o

GameCycle.o: GameCycle.cpp GameCycle.hpp Field.hpp Tile.hpp Robot.hpp \
 Cursor.hpp io/IOCore.hpp io/InputSys.hpp io/OutputSys.hpp \
 io/../Field.hpp io/../Tile.hpp io/../Cursor.hpp
	$(CC) $(CFLAGS) -c ./GameCycle.cpp -o $(OBJ_DIR)/GameCycle.o

GameplayState.o: GameplayState.cpp GameplayState.hpp GameCycle.hpp \
 Field.hpp Tile.hpp Robot.hpp Cursor.hpp io/IOCore.hpp io/InputSys.hpp \
 io/OutputSys.hpp io/../Field.hpp io/../Tile.hpp io/../Cursor.hpp
	$(CC) $(CFLAGS) -c ./GameplayState.cpp -o $(OBJ_DIR)/GameplayState.o

Robot.o: Robot.cpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Robot.cpp -o $(OBJ_DIR)/Robot.o

Tile.o: Tile.cpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Tile.cpp -o $(OBJ_DIR)/Tile.o

Cursor.o: Cursor.cpp Cursor.hpp
	$(CC) $(CFLAGS) -c ./Cursor.cpp -o $(OBJ_DIR)/Cursor.o

Field.o: Field.cpp Field.hpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Field.cpp -o $(OBJ_DIR)/Field.o

clear_obj:
	rm -rf $(OBJ_DIR)

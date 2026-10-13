CC = g++
CFLAGS = -Wall
TARGET = game
OBJ_DIR = obj
OBJECTS = obj/IOCore.o obj/InputSys.o obj/OutputSys.o obj/GameCycle.o obj/Robot.o obj/Tile.o obj/Field.o obj/GameplayState.o obj/Cursor.o 

all: obj_dir $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

obj_dir:
	 if [ ! -d $(OBJ_DIR) ]; then mkdir $(OBJ_DIR); fi

obj/IOCore.o: io/IOCore.cpp io/IOCore.hpp io/InputSys.hpp io/OutputSys.hpp \
 io/../Field.hpp io/../Tile.hpp io/../Robot.hpp io/../Tile.hpp \
 io/../Cursor.hpp io/../Field.hpp
	$(CC) $(CFLAGS) -c ./io/IOCore.cpp -o $(OBJ_DIR)/IOCore.o

obj/InputSys.o: io/InputSys.cpp io/InputSys.hpp
	$(CC) $(CFLAGS) -c ./io/InputSys.cpp -o $(OBJ_DIR)/InputSys.o

obj/OutputSys.o: io/OutputSys.cpp io/OutputSys.hpp io/../Field.hpp \
 io/../Tile.hpp io/../Robot.hpp io/../Tile.hpp io/../Cursor.hpp \
 io/../Field.hpp io/esc_codes.hpp
	$(CC) $(CFLAGS) -c ./io/OutputSys.cpp -o $(OBJ_DIR)/OutputSys.o

obj/GameCycle.o: GameCycle.cpp GameCycle.hpp GameplayState.hpp io/IOCore.hpp \
 io/InputSys.hpp io/OutputSys.hpp io/../Field.hpp io/../Tile.hpp \
 io/../Robot.hpp io/../Tile.hpp io/../Cursor.hpp io/../Field.hpp \
 Field.hpp Cursor.hpp
	$(CC) $(CFLAGS) -c ./GameCycle.cpp -o $(OBJ_DIR)/GameCycle.o

obj/Robot.o: Robot.cpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Robot.cpp -o $(OBJ_DIR)/Robot.o

obj/Tile.o: Tile.cpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Tile.cpp -o $(OBJ_DIR)/Tile.o

obj/Field.o: Field.cpp Field.hpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Field.cpp -o $(OBJ_DIR)/Field.o

obj/GameplayState.o: GameplayState.cpp GameplayState.hpp io/IOCore.hpp \
 io/InputSys.hpp io/OutputSys.hpp io/../Field.hpp io/../Tile.hpp \
 io/../Robot.hpp io/../Tile.hpp io/../Cursor.hpp io/../Field.hpp \
 GameCycle.hpp Field.hpp Cursor.hpp
	$(CC) $(CFLAGS) -c ./GameplayState.cpp -o $(OBJ_DIR)/GameplayState.o

obj/Cursor.o: Cursor.cpp Cursor.hpp Field.hpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Cursor.cpp -o $(OBJ_DIR)/Cursor.o

clear_obj:
	rm -rf $(OBJ_DIR)

CC = g++
CFLAGS = -Wall -Wextra
TARGET = game
OBJ_DIR = obj
OBJECTS = $(OBJ_DIR)/InputSys.o $(OBJ_DIR)/IOCore.o $(OBJ_DIR)/InfoOutput.o $(OBJ_DIR)/OutputSys.o $(OBJ_DIR)/Cursor.o $(OBJ_DIR)/RobotControl.o $(OBJ_DIR)/GameplayState.o $(OBJ_DIR)/GameCycle.o $(OBJ_DIR)/Tile.o $(OBJ_DIR)/Field.o $(OBJ_DIR)/main.o $(OBJ_DIR)/Robot.o 

all: obj_dir $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

obj_dir:
	 if [ ! -d $(OBJ_DIR) ]; then mkdir $(OBJ_DIR); fi

$(OBJ_DIR)/InputSys.o: io/InputSys.cpp io/InputSys.hpp
	$(CC) $(CFLAGS) -c ./io/InputSys.cpp -o $(OBJ_DIR)/InputSys.o

$(OBJ_DIR)/IOCore.o: io/IOCore.cpp io/IOCore.hpp io/InputSys.hpp io/OutputSys.hpp \
 io/../Position.hpp io/../Field.hpp io/../Position.hpp io/../Tile.hpp \
 io/../Robot.hpp io/../Tile.hpp io/../Cursor.hpp io/InfoOutput.hpp \
 io/../Robot.hpp
	$(CC) $(CFLAGS) -c ./io/IOCore.cpp -o $(OBJ_DIR)/IOCore.o

$(OBJ_DIR)/InfoOutput.o: io/InfoOutput.cpp io/InfoOutput.hpp io/OutputSys.hpp \
 io/../Position.hpp io/../Field.hpp io/../Position.hpp io/../Tile.hpp \
 io/../Robot.hpp io/../Tile.hpp io/../Cursor.hpp io/../Robot.hpp \
 io/esc_codes.hpp
	$(CC) $(CFLAGS) -c ./io/InfoOutput.cpp -o $(OBJ_DIR)/InfoOutput.o

$(OBJ_DIR)/OutputSys.o: io/OutputSys.cpp io/OutputSys.hpp io/../Position.hpp \
 io/../Field.hpp io/../Position.hpp io/../Tile.hpp io/../Robot.hpp \
 io/../Tile.hpp io/../Cursor.hpp io/esc_codes.hpp
	$(CC) $(CFLAGS) -c ./io/OutputSys.cpp -o $(OBJ_DIR)/OutputSys.o

$(OBJ_DIR)/Cursor.o: Cursor.cpp Cursor.hpp Position.hpp
	$(CC) $(CFLAGS) -c ./Cursor.cpp -o $(OBJ_DIR)/Cursor.o

$(OBJ_DIR)/RobotControl.o: RobotControl.cpp RobotControl.hpp Field.hpp Position.hpp \
 Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./RobotControl.cpp -o $(OBJ_DIR)/RobotControl.o

$(OBJ_DIR)/GameplayState.o: GameplayState.cpp GameplayState.hpp io/IOCore.hpp \
 io/InputSys.hpp io/OutputSys.hpp io/../Position.hpp io/../Field.hpp \
 io/../Position.hpp io/../Tile.hpp io/../Robot.hpp io/../Tile.hpp \
 io/../Cursor.hpp io/InfoOutput.hpp io/../Robot.hpp GameCycle.hpp \
 Field.hpp Cursor.hpp RobotControl.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./GameplayState.cpp -o $(OBJ_DIR)/GameplayState.o

$(OBJ_DIR)/GameCycle.o: GameCycle.cpp GameCycle.hpp Field.hpp Position.hpp Tile.hpp \
 Robot.hpp Cursor.hpp io/IOCore.hpp io/InputSys.hpp io/OutputSys.hpp \
 io/../Position.hpp io/../Field.hpp io/../Tile.hpp io/../Cursor.hpp \
 io/InfoOutput.hpp io/../Robot.hpp GameplayState.hpp RobotControl.hpp
	$(CC) $(CFLAGS) -c ./GameCycle.cpp -o $(OBJ_DIR)/GameCycle.o

$(OBJ_DIR)/Tile.o: Tile.cpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Tile.cpp -o $(OBJ_DIR)/Tile.o

$(OBJ_DIR)/Field.o: Field.cpp Field.hpp Position.hpp Tile.hpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Field.cpp -o $(OBJ_DIR)/Field.o

$(OBJ_DIR)/main.o: main.cpp Field.hpp Position.hpp Tile.hpp Robot.hpp Cursor.hpp \
 GameCycle.hpp io/IOCore.hpp io/InputSys.hpp io/OutputSys.hpp \
 io/../Position.hpp io/../Field.hpp io/../Tile.hpp io/../Cursor.hpp \
 io/InfoOutput.hpp io/../Robot.hpp GameplayState.hpp RobotControl.hpp
	$(CC) $(CFLAGS) -c ./main.cpp -o $(OBJ_DIR)/main.o

$(OBJ_DIR)/Robot.o: Robot.cpp Robot.hpp
	$(CC) $(CFLAGS) -c ./Robot.cpp -o $(OBJ_DIR)/Robot.o

clear_obj:
	rm -rf $(OBJ_DIR)

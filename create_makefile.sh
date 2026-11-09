#!/bin/bash

MAKEFILE="Makefile"
CC="g++"
CFLAGS="-Wall -Wextra"
TARGET_NAME="game"
OBJ_DIR="obj"


echo "CC = $CC" > $MAKEFILE
echo "CFLAGS = $CFLAGS" >> $MAKEFILE
echo "TARGET = $TARGET_NAME" >> $MAKEFILE
echo "OBJ_DIR = $OBJ_DIR" >> $MAKEFILE

echo -n "OBJECTS = " >> $MAKEFILE
find . -type f -name "*.cpp" -print |
while read file; do
    echo -n "\$(OBJ_DIR)/$(basename -s .cpp $file).o " >> $MAKEFILE
done

echo -e "\n" >> $MAKEFILE


echo "all: obj_dir \$(OBJECTS)" >> $MAKEFILE
echo -e "\t\$(CC) \$(CFLAGS) \$(OBJECTS) -o \$(TARGET)\n" >> $MAKEFILE

echo "obj_dir:" >> $MAKEFILE
echo -e "\t if [ ! -d \$(OBJ_DIR) ]; then mkdir \$(OBJ_DIR); fi\n" >> $MAKEFILE


find . -type f -name "*.cpp" -print |
while read file; do
    ofile="$(basename -s .cpp $file).o"
    echo -n "\$(OBJ_DIR)/" >> $MAKEFILE
    $CC -MM "$file" >> $MAKEFILE
    echo -e "\t\$(CC) \$(CFLAGS) -c $file -o \$(OBJ_DIR)/$ofile\n" >> $MAKEFILE
done

echo "clear_obj:" >> $MAKEFILE
echo -e "\trm -rf \$(OBJ_DIR)/" >> $MAKEFILE

echo "$MAKEFILE was created"

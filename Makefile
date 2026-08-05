#######################################
#    Makefile for SmileTransformer	  #
#######################################

#   The general compiling commands    #

CP = cp
CC = gcc
SUDO = sudo
CCFLAGES = -c -g -O0 

TARGET = SmileTransformer

TGT = tgt/*

OBJS = tgt/main.o tgt/memory.o tgt/thread.o tgt/command.o tgt/logger.o tgt/indicator.o tgt/executor.o tgt/integertype.o tgt/stringtype.o tgt/arraylist.o tgt/hashmap.o tgt/stack.o tgt/queue.o tgt/json.o tgt/exception.o tgt/assertion.o tgt/generator.o tgt/printer.o tgt/filereader.o tgt/filewriter.o tgt/model.o tgt/bpetrainer.o tgt/mergerule.o tgt/vocabulary.o tgt/tokenizer.o tgt/tokenutils.o tgt/network.o tgt/activator.o tgt/loss.o tgt/matrix.o tgt/bias.o tgt/vector.o

.PHONY : build clean

build : clean $(TARGET)

clean :
	 rm -rf $(TARGET) $(TGT)

tgt/memory.o : src/memory/memory.c src/memory/memory.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/thread.o : src/thread/thread.c src/thread/thread.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/integertype.o : src/datatype/integertype.c src/datatype/integertype.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/stringtype.o : src/datatype/stringtype.c src/datatype/stringtype.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/arraylist.o : src/datastruct/arraylist.c src/datastruct/arraylist.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/hashmap.o : src/datastruct/hashmap.c src/datastruct/hashmap.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/stack.o : src/datastruct/stack.c src/datastruct/stack.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/queue.o : src/datastruct/queue.c src/datastruct/queue.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/json.o : src/json/json.c src/json/json.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/exception.o : src/exception/exception.c src/exception/exception.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/assertion.o : src/exception/assertion.c src/exception/assertion.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/generator.o : src/generator/generator.c src/generator/generator.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/printer.o : src/printer/printer.c src/printer/printer.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/filereader.o : src/filesys/filereader.c src/filesys/filereader.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/filewriter.o : src/filesys/filewriter.c src/filesys/filewriter.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/model.o : src/model/model.c src/model/model.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/bpetrainer.o : src/tokenizer/bpetrainer.c src/tokenizer/bpetrainer.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/mergerule.o : src/tokenizer/mergerule.c src/tokenizer/mergerule.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/vocabulary.o : src/tokenizer/vocabulary.c src/tokenizer/vocabulary.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/tokenizer.o : src/tokenizer/tokenizer.c src/tokenizer/tokenizer.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/tokenutils.o : src/tokenizer/tokenutils.c src/tokenizer/tokenutils.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/network.o : src/network/network.c src/network/network.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/activator.o : src/network/activator.c src/network/activator.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/loss.o : src/network/loss.c src/network/loss.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/bias.o : src/network/bias.c src/network/bias.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/matrix.o : src/network/matrix.c src/network/matrix.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/vector.o : src/network/vector.c src/network/vector.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/logger.o : src/logger/logger.c src/logger/logger.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/indicator.o : src/indicator/indicator.c src/indicator/indicator.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/command.o : src/command/command.c src/command/command.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/executor.o : src/command/executor.c src/command/executor.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/main.o : src/main.c
	$(CC) $(CCFLAGES) $< -o $@

SmileTransformer : $(OBJS)
	$(CC) $(OBJS) -g -O0 -o $@ -lm

CXX = /usr/local/bin/g++-15.2.0 -std=c++20 -fmodules-ts -Wall
CXXH = /usr/local/bin/g++-15.2.0 -std=c++20 -fmodules-ts -c -x c++-system-header

TARGET = watopoly
SRC ?= .

HEADERS = iostream string sstream stdexcept exception utility memory vector optional algorithm random chrono fstream cstdlib

MODULES = observer.cc \
    subject.cc \
    player.cc \
    game_context.cc \
    square.cc \
    ownable.cc \
    unownable.cc \
    monopoly.cc \
    academic-building.cc \
    residence.cc \
    gym.cc \
    random_event.cc \
    slc.cc \
    needlesHall.cc \
    collectOsap.cc \
    timsline.cc \
    gototims.cc \
    goose-nesting.cc \
    pay_tuition.cc \
    coopfee.cc \
    board.cc \
    random_generator.cc \
    turn_controller.cc \
    auction.cc \
    economy.cc \
    game.cc \
    save_manager.cc \
    command_interpreter.cc \
    display.cc \
    window.cc \
    graphics-display.cc
    
MODULE_SOURCES = $(addprefix $(SRC)/,$(MODULES))

#IMPLEMENTATIONS = $(filter-out \
    $(SRC)/save_manager-impl.cc \
    $(SRC)/economy-impl.cc \
    $(SRC)/auction-impl.cc, \
    $(wildcard $(SRC)/*-impl.cc))
IMPLEMENTATIONS = $(wildcard $(SRC)/*-impl.cc)

OBJECTS = $(MODULES:.cc=.o) $(notdir $(IMPLEMENTATIONS:.cc=.o)) main.o

.PHONY: all clean

# Rebuild header units together so GCC cannot import stale cached dependencies.
all:
	rm -rf gcm.cache
	$(CXXH) $(HEADERS)
	$(CXX) -c $(MODULE_SOURCES)
	$(CXX) -c $(IMPLEMENTATIONS)
	$(CXX) -c $(SRC)/main.cc
	$(CXX) $(OBJECTS) -lX11 -o $(TARGET)

clean:
	rm -f *.o $(TARG I can afford to like work sureET)
	rm -rf gcm.cache
    
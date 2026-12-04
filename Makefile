# GCC C++20 module build
CXX = g++-14
CXXFLAGS = -std=c++20 -fmodules-ts -Wall -Wextra -g
LDLIBS = -lX11
TARGET = biquadris
SOURCES = block.cc block-impl.cc \
		view.cc \
		board.cc board-impl.cc \
		basicboard.cc basicboard-impl.cc \
		level.cc level-impl.cc \
		level0.cc level0-impl.cc \
		level1.cc level1-impl.cc \
		level2.cc level2-impl.cc \
		level3.cc level3-impl.cc \
		level4.cc level4-impl.cc \
		levelfactory.cc levelfactory-impl.cc \
		boarddecorator.cc boarddecorator-impl.cc \
		blind.cc blind-impl.cc \
		heavy.cc heavy-impl.cc \
		player.cc player-impl.cc \
		observer.cc \
		game.cc game-impl.cc \
		textdisplay.cc textdisplay-impl.cc \
		command.cc command-impl.cc \
		trie.cc trie-impl.cc \
		commandparser.cc commandparser-impl.cc \
		window.cc window-impl.cc \
		graphicsdisplay.cc graphicsdisplay-impl.cc \
		main.cc
OBJECTS = $(SOURCES:.cc=.o)
HEADERS = cstdlib fstream iostream map memory stdexcept string utility vector

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@ $(LDLIBS)

gcm.cache/.headers: Makefile
	$(CXX) $(CXXFLAGS) -c -x c++-system-header $(HEADERS)
	@touch $@

%.o: %.cc gcm.cache/.headers
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Explicit module interface prerequisites
block-impl.o: block.o
view.o: block.o
board.o: block.o view.o
board-impl.o: board.o
basicboard.o: block.o board.o view.o
basicboard-impl.o: basicboard.o block.o board.o view.o
level.o: block.o
level-impl.o: level.o
level0.o: block.o level.o
level0-impl.o: block.o level0.o
observer.o: view.o
level1.o: block.o level.o
level1-impl.o: block.o level1.o
level2.o: block.o level.o
level2-impl.o: block.o level2.o
level3.o: block.o level.o
level3-impl.o: block.o level.o level3.o
level4.o: block.o level.o
level4-impl.o: block.o level.o level4.o
levelfactory.o: level.o
levelfactory-impl.o: level.o level0.o level1.o level2.o level3.o level4.o levelfactory.o
boarddecorator.o: board.o block.o view.o
boarddecorator-impl.o: boarddecorator.o board.o block.o view.o
blind.o: board.o view.o boarddecorator.o
blind-impl.o: blind.o board.o view.o boarddecorator.o
heavy.o: board.o boarddecorator.o
heavy-impl.o: heavy.o board.o boarddecorator.o
player.o: board.o block.o level.o view.o
player-impl.o: player.o board.o block.o view.o level.o basicboard.o levelfactory.o blind.o heavy.o
game.o: player.o observer.o board.o view.o
game-impl.o: game.o board.o view.o player.o observer.o
textdisplay.o: observer.o view.o
textdisplay-impl.o: textdisplay.o view.o
main.o: game.o levelfactory.o graphicsdisplay.o textdisplay.o commandparser.o
command.o: game.o
command-impl.o: command.o game.o board.o
trie-impl.o: trie.o
commandparser.o: command.o trie.o game.o
commandparser-impl.o: commandparser.o command.o trie.o game.o
window-impl.o: window.o
graphicsdisplay.o: observer.o view.o window.o
graphicsdisplay-impl.o: graphicsdisplay.o view.o window.o

clean:
	rm -rf gcm.cache *.o $(TARGET)

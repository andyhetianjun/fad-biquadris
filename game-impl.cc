// implement turns, restart, special actions, observer notifs

module game;
import <string>;
import <iostream>;
import board;
import view;
import player;
import observer;

using namespace std;

Game::Game(int startLevel, const string& file1, const string& file2)
    : players{Player{startLevel, file1}, Player{startLevel, file2}} {}

bool Game::isGameOver() const { return gameOver; }

void Game::play() {
    // todo
}

void Game::restart() {
    // todo
}

void Game::switchTurn() {
    // todo
}

void Game::move(Direction dir, int multiplier, istream& in) {
    // todo
}

void Game::rotate(Rotation dir, int multiplier, istream& in) {
    // todo
}

void Game::drop(int multiplier, istream& in) {
    // todo
}

void Game::levelUp(int multiplier) {
    // todo
}

void Game::levelDown(int multiplier) {
    // todo
}

void Game::setRandom() {
    // todo
}

void Game::setNoRandom(const string& filename) {
    // todo
}

void Game::replaceCurrentBlock(char) {
    // todo
}

void Game::attach(Observer& observer) {
    // todo
}

void Game::detach(Observer& observer) {
    // todo
}

void Game::notifyObservers() {
    // todo
}

GameView Game::draw() const {
    // todo
}

void Game::finishDrop(istream& in) {
    // todo
}

void Game::chooseSpecialAction(istream& in) {
    // todo
}

void Game::updateHighScore() {
    // todo
}

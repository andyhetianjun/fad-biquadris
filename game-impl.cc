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

void Game::move(Direction, int, std::istream&) {
    // todo
}

void Game::rotate(Rotation, int, std::istream&) {
    // todo
}

void Game::drop(int, std::istream&) {
    // todo
}

void Game::levelUp(int) {
    // todo
}

void Game::levelDown(int) {
    // todo
}

void Game::setRandom() {
    // todo
}

void Game::setNoRandom(const std::string&) {
    // todo
}

void Game::replaceCurrentBlock(char) {
    // todo
}

void Game::attach(Observer&) {
    // todo
}

void Game::detach(Observer&) {
    // todo
}

void Game::notifyObservers() {
    // todo
}

GameView Game::draw() const {
    // todo
}

void Game::finishDrop(std::istream&) {
    // todo
}

void Game::chooseSpecialAction(std::istream&) {
    // todo
}

void Game::updateHighScore() {
    // todo
}

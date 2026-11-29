// declare makeLevel factory function.

export module levelfactory;
import <memory>;
import <string>;
improt level;

export std::unique_ptr<Level> makeLevel(int n, const std::string& sequenceFile);

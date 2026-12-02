// declare makeLevel factory function.

export module levelfactory;
import <memory>;
import <string>;
import level;

export const int MINLEVEL = 0;
export const int MAXLEVEL = 4;

export std::unique_ptr<Level> makeLevel(int n, const std::string& sequenceFile);

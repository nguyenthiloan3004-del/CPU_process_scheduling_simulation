#ifndef INPUT_H
#define INPUT_H

#include "FCFS.h"
#include <vector>
#include <string>

bool checkInput(const std::vector<Process>& processes, int q);

bool inputFromKeyboard(std::vector<Process>& processes, int& q);

bool inputFromFile(const std::string& filename,
                   std::vector<Process>& processes, int& q);

#endif 
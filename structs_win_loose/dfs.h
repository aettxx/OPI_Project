#pragma once
#include <vector>
#include <string>
#include "dfs.h"

void dfs(int x, int y, std::vector<std::string>& map);
void cleaning(std::vector<std::string>& map);
void spawn_player(std::vector<std::string>& map);
void spawn_heal(std::vector<std::string>& map);
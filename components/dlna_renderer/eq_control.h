#pragma once
#include <string>
namespace esphome { namespace streamer_eq {
void load();
std::string get();
std::string probe();
bool set(const std::string &body,bool save);
} }

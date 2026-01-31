#pragma once
#include <gtkmm/gestureclick.h>
#include <gtkmm/grid.h>

class nepenthes;
class key;

class layout : public Gtk::Grid {
public:
  layout(nepenthes *win, const std::string &);
  void handle_keycode(key *, const bool &);

private:
  nepenthes *window;
  std::string keymap_name;

  std::map<std::string, std::vector<std::pair<int, std::vector<std::string>>>>
      layout_map;
  std::vector<std::pair<int, std::vector<std::string>>> keymap;
  std::map<int, int> mod_map;
  int mods;
  long last_shift_time;
  bool shift_held;
  bool shift_temp;

  void load();
  long get_time_in_us();
};

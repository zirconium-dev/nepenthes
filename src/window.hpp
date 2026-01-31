#pragma once
#include "config.h"
#include "input-method-unstable-v2.h"
#include "virtual-keyboard-unstable-v1.h"
#include <gtkmm/window.h>

class layout;

class nepenthes : public Gtk::Window {
public:
  nepenthes(Config *);
  Config *config_main;

  zwp_virtual_keyboard_manager_v1 *keyboard_manager;
  zwp_input_method_manager_v2 *input_method_manager;

  void create_virtual_keyboard();
  void create_input_manager();
  void press_key(const int &, const int &);
  void set_modifier(const int &);

private:
  GdkDisplay *gdk_display;
  GdkSeat *gdk_seat;
  wl_seat *seat;

  zwp_virtual_keyboard_v1 *virtual_keyboard;
  zwp_input_method_v2 *input_method;
  layout *layout_board;

  void initialize_protos();
};

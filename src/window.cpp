#include "window.hpp"
#include "config.h"
#include "glib.h"
#include "layout.hpp"

#include <glib.h>
#include <glibmm/main.h>
#include <gtk4-layer-shell.h>
#include <gtkmm/cssprovider.h>

nepenthes::nepenthes(Config *cfg) {
  this->config_main = cfg;

  gtk_layer_init_for_window(gobj());
  gtk_layer_set_namespace(gobj(), "nepenthes");
  gtk_layer_set_layer(gobj(), GTK_LAYER_SHELL_LAYER_OVERLAY);
  // gtk_layer_auto_exclusive_zone_enable(gobj());

  gtk_layer_set_anchor(gobj(), GTK_LAYER_SHELL_EDGE_BOTTOM, true);
  gtk_layer_set_anchor(gobj(), GTK_LAYER_SHELL_EDGE_LEFT, true);
  gtk_layer_set_anchor(gobj(), GTK_LAYER_SHELL_EDGE_RIGHT, true);

  // Initialization
  set_name("nepenthes");
  set_default_size(-1, atoi(config_main->height));
  initialize_protos();

  layout_board = Gtk::make_managed<layout>(this, config_main->layout);
  set_child(*layout_board);
  layout_board->set_margin(atoi(config_main->margin));

  g_autofree gchar *css_path = NULL;

  // Load default config
  gchar *usr_css = g_strdup("/usr/share/nephentes/style.css");
  gchar *etc_css = g_strdup("/etc/nephentes/style.css");
  gchar *user_css =
      g_strdup_printf("%s%s", g_get_user_config_dir(), "/nepenthes/style.css");

  if (g_file_test(user_css, G_FILE_TEST_EXISTS))
    css_path = user_css;
  else if (g_file_test(etc_css, G_FILE_TEST_EXISTS))
    css_path = etc_css;
  else if (g_file_test(usr_css, G_FILE_TEST_EXISTS))
    css_path = usr_css;
  else {
    g_error("No css found");
  }
  g_debug("Loaded CSS style from %s", css_path);

  if (!g_file_test(css_path, G_FILE_TEST_EXISTS)) {
    return;
  }
  auto css = Gtk::CssProvider::create();
  css->load_from_path(css_path);
  auto style_context = this->get_style_context();
  style_context->add_provider_for_display(this->property_display(), css,
                                          GTK_STYLE_PROVIDER_PRIORITY_USER);
}

#include "main.hpp"
#include "config.h"
#include "glib.h"
#include "window.hpp"
#include <dlfcn.h>
#include <gtkmm/application.h>
#include <json-glib/json-glib.h>

int main(int argc, char **argv) {
  g_autofree gchar *config_path = NULL;

  g_autofree gchar *usr_config = strdup("/usr/share/nephentes/config.json");
  g_autofree gchar *etc_config = strdup("/etc/nephentes/config.json");
  g_autofree gchar *user_config = g_strdup_printf(
      "%s%s", g_get_user_config_dir(), "/nepenthes/config.json");

  if (g_file_test(user_config, G_FILE_TEST_EXISTS))
    config_path = user_config;
  else if (g_file_test(etc_config, G_FILE_TEST_EXISTS))
    config_path = etc_config;
  else if (g_file_test(usr_config, G_FILE_TEST_EXISTS))
    config_path = usr_config;

  if (config_path) {
    g_debug("Loaded config from %s", config_path);
  }

  JsonParser *parser = json_parser_new();
  GError *error = NULL;

  g_autofree Config *app_config = (Config *)g_malloc(sizeof(Config));
  app_config->height = strdup("500");
  app_config->margin = strdup("10");
  app_config->layout = strdup("full");
  if (config_path) {
    json_parser_load_from_file(parser, config_path, &error);
    if (error) {
      g_print("Unable to parse `%s': %s\n", config_path, error->message);
      g_error_free(error);
    }
    JsonObject *root_obj;
    JsonNode *root;

    if (!(root = json_parser_get_root(parser)) ||
        !JSON_NODE_HOLDS_OBJECT(root) ||
        !(root_obj = json_node_get_object(root))) {
      g_error("um");
    }

    if (json_object_has_member(root_obj, "margin")) {
      app_config->margin = strdup(
          json_node_get_string(json_object_get_member(root_obj, "margin")));
      g_debug("hi");
    }
    if (json_object_has_member(root_obj, "height")) {
      app_config->height = strdup(
          json_node_get_string(json_object_get_member(root_obj, "height")));
    }
    if (json_object_has_member(root_obj, "layout")) {
      app_config->layout = strdup(
          json_node_get_string(json_object_get_member(root_obj, "layout")));
    }
  }

  while (true) {
    switch (getopt(argc, argv, "m:H:l:vh")) {

    case 'm':
      app_config->margin = optarg;
      continue;

    case 'H':
      app_config->height = optarg;
      continue;

    case 'l':
      app_config->layout = optarg;
      continue;

    case 'h':
    default:
      g_print("usage:\n");
      g_print("  nepenthes [argument...]:\n\n");
      g_print("arguments:\n");
      g_print("  -m	Set margin\n");
      g_print("  -h	Set height\n");
      g_print("  -l	Set layout\n");
      g_print("  -h	Show this help message\n");
      return 0;

    case -1:
      break;
    }

    break;
  }

  Glib::RefPtr<Gtk::Application> app =
      Gtk::Application::create("io.github.tulilirockz.nepenthes");
  app->hold();

  new nepenthes(app_config);

  return app->run();
}

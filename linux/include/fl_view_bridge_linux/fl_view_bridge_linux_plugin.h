#ifndef FLUTTER_PLUGIN_FL_VIEW_BRIDGE_LINUX_PLUGIN_H_
#define FLUTTER_PLUGIN_FL_VIEW_BRIDGE_LINUX_PLUGIN_H_

#include <flutter_linux/flutter_linux.h>

G_BEGIN_DECLS

#ifdef FLUTTER_PLUGIN_IMPL
#define FLUTTER_PLUGIN_EXPORT __attribute__((visibility("default")))
#else
#define FLUTTER_PLUGIN_EXPORT
#endif

typedef struct _FlViewBridgeLinuxPlugin FlViewBridgeLinuxPlugin;
typedef struct {
  GObjectClass parent_class;
} FlViewBridgeLinuxPluginClass;

FLUTTER_PLUGIN_EXPORT GType fl_view_bridge_linux_plugin_get_type();

FLUTTER_PLUGIN_EXPORT void fl_view_bridge_linux_plugin_register_with_registrar(
    FlPluginRegistrar* registrar);
//********************Fl View Bridge********************************* */
FLUTTER_PLUGIN_EXPORT void* get_flutter_view_handle();

FLUTTER_PLUGIN_EXPORT void set_flutter_view_color(void* view_handle,
                                                  const char* color_hex);
FLUTTER_PLUGIN_EXPORT void set_flutter_window_title(void* view_handle,
                                                    const char* title);

G_END_DECLS

#endif  // FLUTTER_PLUGIN_FL_VIEW_BRIDGE_LINUX_PLUGIN_H_

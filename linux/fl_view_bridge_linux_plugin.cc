#include "include/fl_view_bridge_linux/fl_view_bridge_linux_plugin.h"

#include <flutter_linux/flutter_linux.h>
#include <gtk/gtk.h>
#include <sys/utsname.h>

#include <cstring>

#include "fl_view_bridge_linux_plugin_private.h"

#define FL_VIEW_BRIDGE_LINUX_PLUGIN(obj)                                     \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), fl_view_bridge_linux_plugin_get_type(), \
                              FlViewBridgeLinuxPlugin))

struct _FlViewBridgeLinuxPlugin {
  GObject parent_instance;
};

//********************Fl View Bridge********************************* */
// Global pointer အနေနဲ့ သိမ်းထားရန်
static void* global_flutter_view_handle = nullptr;

G_DEFINE_TYPE(FlViewBridgeLinuxPlugin, fl_view_bridge_linux_plugin,
              g_object_get_type())

// Called when a method call is received from Flutter.
static void fl_view_bridge_linux_plugin_handle_method_call(
    FlViewBridgeLinuxPlugin* self, FlMethodCall* method_call) {
  g_autoptr(FlMethodResponse) response = nullptr;

  const gchar* method = fl_method_call_get_name(method_call);

  if (strcmp(method, "getPlatformVersion") == 0) {
    response = get_platform_version();
  } else {
    response = FL_METHOD_RESPONSE(fl_method_not_implemented_response_new());
  }

  fl_method_call_respond(method_call, response, nullptr);
}

FlMethodResponse* get_platform_version() {
  struct utsname uname_data = {};
  uname(&uname_data);
  g_autofree gchar* version = g_strdup_printf("Linux %s", uname_data.version);
  g_autoptr(FlValue) result = fl_value_new_string(version);
  return FL_METHOD_RESPONSE(fl_method_success_response_new(result));
}

static void fl_view_bridge_linux_plugin_dispose(GObject* object) {
  G_OBJECT_CLASS(fl_view_bridge_linux_plugin_parent_class)->dispose(object);
}

static void fl_view_bridge_linux_plugin_class_init(
    FlViewBridgeLinuxPluginClass* klass) {
  G_OBJECT_CLASS(klass)->dispose = fl_view_bridge_linux_plugin_dispose;
}

static void fl_view_bridge_linux_plugin_init(FlViewBridgeLinuxPlugin* self) {}

static void method_call_cb(FlMethodChannel* channel, FlMethodCall* method_call,
                           gpointer user_data) {
  FlViewBridgeLinuxPlugin* plugin = FL_VIEW_BRIDGE_LINUX_PLUGIN(user_data);
  fl_view_bridge_linux_plugin_handle_method_call(plugin, method_call);
}

void fl_view_bridge_linux_plugin_register_with_registrar(
    FlPluginRegistrar* registrar) {
  //********************Fl View Bridge********************************* */
  // ၁။ Flutter ရဲ့ Native View ကို ဖမ်းယူတယ်
  FlView* fl_view = fl_plugin_registrar_get_view(registrar);

  // ၂။ ရလာတဲ့ Pointer ကို Global Variable ထဲ ထည့်သိမ်းထားလိုက်တယ်
  global_flutter_view_handle = static_cast<void*>(fl_view);

  //***************************************************** */
  FlViewBridgeLinuxPlugin* plugin = FL_VIEW_BRIDGE_LINUX_PLUGIN(
      g_object_new(fl_view_bridge_linux_plugin_get_type(), nullptr));

  g_autoptr(FlStandardMethodCodec) codec = fl_standard_method_codec_new();
  g_autoptr(FlMethodChannel) channel =
      fl_method_channel_new(fl_plugin_registrar_get_messenger(registrar),
                            "fl_view_bridge_linux", FL_METHOD_CODEC(codec));
  fl_method_channel_set_method_call_handler(
      channel, method_call_cb, g_object_ref(plugin), g_object_unref);

  g_object_unref(plugin);
}

//********************Fl View Bridge********************************* */
void* get_flutter_view_handle() { return global_flutter_view_handle; }

void set_flutter_view_color(void* view_handle, const char* color_hex) {
  if (view_handle == nullptr) return;

  GtkWidget* view = GTK_WIDGET(view_handle);

  GtkCssProvider* provider = gtk_css_provider_new();

  // 💡 Selector ကို explicit ဖြစ်အောင် 'window' သို့မဟုတ် '*' ပေးပြီး
  // background-color ရဲ့ syntax ကို ရှင်းရှင်းလင်းလင်း ပြင်လိုက်ပါတယ် (semicolon သေချာထည့်ပါ)
  gchar* css = g_strdup_printf("* { background-color: %s; }", color_hex);

  GError* error = NULL;
  gtk_css_provider_load_from_data(provider, css, -1, &error);

  // Error ရှိရင် Console မှာ မြင်ရအောင် စစ်ဆေးမယ်
  if (error != NULL) {
    g_warning("CSS Parsing Error: %s", error->message);
    g_error_free(error);
  } else {
    GtkStyleContext* context = gtk_widget_get_style_context(view);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider),
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
  }

  g_free(css);
  g_object_unref(provider);

  gtk_widget_queue_draw(view);
}

void set_flutter_window_title(void* view_handle, const char* title) {
  if (view_handle == nullptr) return;

  // FlView ရဲ့ Top-level Window (GtkWindow) ကို လှမ်းယူတာပါ
  GtkWidget* toplevel = gtk_widget_get_toplevel(GTK_WIDGET(view_handle));

  if (GTK_IS_WINDOW(toplevel)) {
    gtk_window_set_title(GTK_WINDOW(toplevel), title);
  }
}

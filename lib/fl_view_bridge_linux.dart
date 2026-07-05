import 'dart:ffi';

import 'package:ffi/ffi.dart';
import 'package:fl_view_bridge_linux/fl_view_bridge_linux_bindings_generated.dart';

void setWindowTitle(String title) {
  final viewPointer = get_flutter_view_handle();
  if (viewPointer == nullptr) {
    print("Flutter View Pointer Address: $viewPointer");
    return;
  }
  final titlePtr = title.toNativeUtf8();
  set_flutter_window_title(viewPointer, titlePtr.cast<Char>());

  calloc.free(titlePtr);
}

void testView() {
  final viewPointer = get_flutter_view_handle();

  print("Flutter View Pointer Address: $viewPointer");

  if (viewPointer == nullptr) {
    print(
      "Warning: View Pointer က null ဖြစ်နေပါတယ်၊ Register မလုပ်ရသေးခင် ခေါ်မိလို့ ဖြစ်နိုင်ပါတယ်။",
    );
    return;
  }
  if (viewPointer != nullptr) {
    // ဥပမာ - အနီရောင် ပြောင်းချင်ရင် "#FF0000"
    final colorPtr = "rgb(255, 0, 0)".toNativeUtf8();

    // Bindings ထဲက generated function ကို လှမ်းခေါ်တာပါ
    set_flutter_view_color(viewPointer, colorPtr.cast<Char>());

    malloc.free(colorPtr);
    print(
      "Window Background ကို အနီရောင် ပြောင်းလဲရန် တောင်းဆိုမှု အောင်မြင်ပါသည်။",
    );
  }
}

import 'package:fl_view_bridge_linux/fl_view_bridge_linux.dart';
import 'package:flutter/material.dart';

void main() {
  runApp(MaterialApp(home: const MyApp()));
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.transparent, // 👈 ဒါကို အကြည်ရောင် ထားပေးပါ
      body: Container(
        color: Colors.transparent, // 👈 ဒါလည်း Transparent လုပ်ပေးပါ
        child: Center(
          child: ElevatedButton(
            onPressed: testView, // FFI ခေါ်မယ့် ခလုတ်
            child: Text("Change to Red"),
          ),
        ),
      ),
      floatingActionButton: FloatingActionButton(
        onPressed: () {
          setWindowTitle("i am title");
        },
      ),
    );
  }
}

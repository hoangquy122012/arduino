#include <Arduino.h>
#include <BluetoothSerial.h>
#include <ESP32Servo.h>
BluetoothSerial SerialBT;

Servo myservo;  // Tạo đối tượng servo

void setup() {
  Serial.begin(115200);
  SerialBT.begin("anca-vutru"); 
  myservo.attach(13);  // Gắn servo vào chân GPIO 13
  myservo.write(90);   // Đặt servo ở vị trí ban đầu
} 

void loop() {
  if (SerialBT.available()) {
    // Đọc toàn bộ chuỗi cho đến khi gặp ký tự xuống dòng
    String lenh = SerialBT.readStringUntil('\n');
    lenh.trim();          // Xóa khoảng trắng thừa
    lenh.toLowerCase();   // Chuyển thành chữ thường
    int goc = lenh.toInt();  // Chuyển chuỗi thành số nguyên
    Serial.print("Lệnh nhận được: ");
    Serial.println(lenh);

    myservo.write(goc);  // Đặt servo về vị trí trung tâm
    SerialBT.println("Quay den goc: " + String(goc));  // Gửi phản hồi về điện thoại
    SerialBT.println(goc);  // Đảm bảo dữ liệu được gửi đi
  }
}
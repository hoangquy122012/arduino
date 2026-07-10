#include <BluetoothSerial.h>
BluetoothSerial SerialBT;

// Định nghĩa chân GPIO
int ledPin = 19;   // LED đỏ
int greenPin = 23; // LED xanh lá
int bluePin = 5;   // LED xanh dương

void setup() {
  Serial.begin(115200);
  SerialBT.begin("anca-vutru"); 
  
  pinMode(ledPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  
  // Tắt tất cả LED ban đầu
  digitalWrite(ledPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
  
  Serial.println("Thiết bị đã sẵn sàng. Hãy gửi lệnh: red, green, blue, hoặc off");
} 

void loop() {
  if (SerialBT.available()) {
    // Đọc toàn bộ chuỗi cho đến khi gặp ký tự xuống dòng
    String lenh = SerialBT.readStringUntil('\n');
    lenh.trim();          // Xóa khoảng trắng thừa
    lenh.toLowerCase();   // Chuyển thành chữ thường
    
    Serial.print("Lệnh nhận được: ");
    Serial.println(lenh);

    if (lenh == "red") {
      digitalWrite(ledPin, HIGH);
      digitalWrite(greenPin, LOW);
      digitalWrite(bluePin, LOW);
    } else if (lenh == "green") {
      digitalWrite(ledPin, LOW);
      digitalWrite(greenPin, HIGH);
      digitalWrite(bluePin, LOW);
    } else if (lenh == "blue") {
      digitalWrite(ledPin, LOW);
      digitalWrite(greenPin, LOW);
      digitalWrite(bluePin, HIGH);
    } else if (lenh == "off") {
      digitalWrite(ledPin, LOW);
      digitalWrite(greenPin, LOW);
      digitalWrite(bluePin, LOW);
    } else {
      Serial.println("Lệnh không hợp lệ!");
    }
  }
}
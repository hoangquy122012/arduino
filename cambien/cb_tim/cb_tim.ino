#include <MAX30105.h>
#include <Wire.h>
#include <heartRate.h>

MAX30105 tim;
float bpm;

float do_nhip_tim(long ir){
    static long lastBeat = 0;
    static float samples[4] = {0,0,0,0};
    static byte index = 0;
    if (checkForBeat(ir)) {
        long now = millis();
        if (lastBeat == 0) {
            lastBeat = now;
            return -1;
        }
        float bpm = 60000.0 / (now - lastBeat);
        lastBeat = now;
        samples[index] = bpm;
        index = (index + 1) % 4;
        float avg = (samples[0] + samples[1] + samples[2] + samples[3]) / 4;  
        return avg;
    }
    return -1;
}

void setup() {                         
    Serial.begin(9600);
    if (!tim.begin()) {                 
        Serial.println("Không tìm thấy cảm biến TiM");  
        while (1) {}
    }
    tim.setup();
    Serial.println("Hoạt động được");
}

void loop() {                    
    long ir = tim.getIR();
    if (ir < 50000) {
        Serial.println("Đặt ngón tay lên cảm biến!");
    } else {
        bpm = do_nhip_tim(ir);
        if (bpm > 0)
        {
            Serial.print("Nhịp tim:");
            Serial.print(bpm, 0);
            Serial.println(" BPM");   
        }
    }
    delay(20);
}
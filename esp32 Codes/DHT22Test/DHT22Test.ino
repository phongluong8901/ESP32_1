// Example testing sketch for various DHT humidity/temperature sensors --> Chú thích: Bản code mẫu để kiểm tra cho các dòng cảm biến độ ẩm/nhiệt độ DHT khác nhau
// Written by ladyada, public domain --> Chú thích: Được viết bởi ladyada (sáng lập viên Adafruit), thuộc quyền sở hữu công cộng

// REQUIRES the following Arduino libraries: --> Chú thích: ĐOẠN CODE NÀY YÊU CẦU cài đặt các thư viện Arduino sau:
// - DHT Sensor Library: https://github.com/adafruit/DHT-sensor-library --> Thư viện đọc cảm biến DHT của Adafruit
// - Adafruit Unified Sensor Lib: https://github.com/adafruit/Adafruit_Sensor --> Thư viện cảm biến hợp nhất của Adafruit

#include "DHT.h" // Nhúng file thư viện "DHT.h" vào chương trình để có thể sử dụng các hàm đọc cảm biến được viết sẵn

#define DHTPIN 27     // Định nghĩa hằng số tên DHTPIN bằng 27 (Khai báo chân tín hiệu Data của cảm biến DHT nối vào chân GPIO 27)

#define DHTTYPE DHT22   // Định nghĩa hằng số tên DHTTYPE là dòng DHT22 (Khai báo loại cảm biến đang dùng là DHT22 hoặc AM2302, AM2321)


DHT dht(DHTPIN, DHTTYPE); // Khởi tạo một đối tượng cấu trúc cảm biến đặt tên là "dht" và truyền vào 2 tham số: chân cắm (27) và loại cảm biến (DHT22)

// --- HÀM CẤU HÌNH (Chạy duy nhất một lần khi mạch khởi động) ---
void setup() {
  Serial.begin(9600); // Khởi động cổng truyền thông nối tiếp Serial với tốc độ Baudrate là 9600 để truyền dữ liệu lên máy tính
  Serial.println("DHTxx test!"); // Gửi chuỗi chữ "DHTxx test!" lên màn hình Serial Monitor của máy tính và xuống dòng

  dht.begin(); // Kích hoạt phần cứng và bắt đầu cho phép đối tượng cảm biến "dht" chuẩn bị đo đạc dữ liệu
}

// --- HÀM VÒNG LẶP CHÍNH (Chạy lặp đi lặp lại vô hạn) ---
void loop() {
  // Wait a few seconds between measurements. --> Chú thích: Chờ một vài giây giữa các lần đo đạc dữ liệu thực tế
  delay(2000); // Tạm dừng chương trình trong 2000 mili-giây (2 giây). Cảm biến DHT22 cần tối thiểu 2 giây giữa các lần đọc để dữ liệu không bị lỗi
  
  float h = dht.readHumidity(); // Gọi hàm readHumidity() của thư viện để đọc giá trị độ ẩm và gán vào biến "h" thuộc kiểu số thực (float)
  
  float t = dht.readTemperature(); // Gọi hàm readTemperature() của thư viện để đọc giá trị nhiệt độ (độ C) và gán vào biến "t" thuộc kiểu số thực (float)
  
  Serial.print("Humidity: "); // Gửi chuỗi chữ "Humidity: " lên Serial Monitor (nhưng không xuống dòng)
  
  Serial.print(h); // In giá trị độ ẩm chứa trong biến số thực "h" lên màn hình (ví dụ: 65.50)
  
  Serial.print("%  Temperature: "); // Tiếp tục in chuỗi chữ "%  Temperature: " để làm đẹp giao diện hiển thị
  
  Serial.print(t); // In giá trị nhiệt độ chứa trong biến số thực "t" lên màn hình (ví dụ: 28.30)
  
  Serial.println("°C "); // In ký hiệu đơn vị "°C " lên màn hình, đồng thời xuống dòng (println) để chuẩn bị cho chu kỳ in tiếp theo sau 2 giây
  
}
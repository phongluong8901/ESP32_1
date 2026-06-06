/***************************************************
Complete IoT Project with DHT22, Relay and ESP32 Huzzah Board

DHT Sensor connected to PIn 27
Relay Connected to Pin 12
 ****************************************************/
// --> Khối chú thích mô tả dự án: Đọc cảm biến DHT22 chân 27, điều khiển Relay chân 12 dùng mạch ESP32 Huzzah.

#include <WiFi.h> // Nhúng thư viện Wi-Fi để ESP32 có thể bật modem Wi-Fi và kết nối mạng nội bộ
#include "Adafruit_MQTT.h" // Nhúng thư viện cấu trúc lõi cho giao thức MQTT của Adafruit
#include "Adafruit_MQTT_Client.h" // Nhúng thư viện tạo phần mềm Client (máy trạm) MQTT để kết nối với Broker

/************************* WiFi Access Point *********************************/

#define WLAN_SSID       "Robotics Lab"  // Định nghĩa hằng số chứa tên mạng Wi-Fi (SSID) mà mạch sẽ kết nối vào
#define WLAN_PASS       "Robotics@321"  // Định nghĩa hằng số chứa mật khẩu đăng nhập của mạng Wi-Fi đó

/************************* Adafruit.io Setup *********************************/

#define AIO_SERVER      "io.adafruit.com" // Định nghĩa địa chỉ máy chủ (MQTT Broker) của Adafruit IO
#define AIO_SERVERPORT  1883              // Định nghĩa cổng kết nối MQTT tiêu chuẩn (Cổng không mã hóa SSL)
#define AIO_USERNAME    "amitrana3348"  // Định nghĩa tên tài khoản người dùng đăng nhập trên nền tảng Adafruit IO
#define AIO_KEY         "3e359482c74e59509c3f50ab76e3a80958f55033"  // Định nghĩa mã khóa bí mật (AIO Key) để xác thực tài khoản

#include "DHT.h" // Nhúng thư viện đọc cảm biến dòng DHT của Adafruit
#define DHTPIN 27 // Định nghĩa hằng số DHTPIN bằng 27 (Chân DATA của cảm biến nối với chân GPIO 27)
#define DHTTYPE DHT22   // Định nghĩa hằng số DHTTYPE là dòng cảm biến DHT22
DHT dht(DHTPIN, DHTTYPE); // Khởi tạo đối tượng cảm biến đặt tên là "dht" với các thông số vừa định nghĩa

int rel = 12; // Tạo một biến số nguyên tên "rel" gán bằng 12 (Định nghĩa chân điều khiển Relay nối vào GPIO 12)


/************ Global State (you don't need to change this!) ******************/
// --> Khối khởi tạo trạng thái toàn cục (Không cần thay đổi các dòng này)

WiFiClient client; // Khởi tạo một đối tượng mạng client TCP thông thường của vi điều khiển
// Khởi tạo đối tượng khách trạm MQTT bằng cách truyền vào client mạng, địa chỉ server, cổng, tài khoản và mã khóa bí mật
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

/****************************** Feeds ***************************************/
// Khối định nghĩa các đường dẫn luồng dữ liệu (Feeds) trên Đám mây Adafruit IO

// Khai báo 2 luồng dùng để ĐẨY dữ liệu từ ESP32 LÊN mây (Publish)
Adafruit_MQTT_Publish temperature = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/temperature"); // Luồng gửi dữ liệu nhiệt độ
Adafruit_MQTT_Publish humidity = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/humidity"); // Luồng gửi dữ liệu độ ẩm

// Khai báo 2 luồng dùng để ĐÓN NHẬN dữ liệu/lệnh từ trên mây HẠ xuống ESP32 (Subscribe)
Adafruit_MQTT_Subscribe relay = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/relay"); // Luồng nhận lệnh điều khiển Relay
Adafruit_MQTT_Subscribe led = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/led"); // Luồng nhận lệnh điều khiển đèn LED tích hợp

/*************************** Sketch Code ************************************/

// Bug workaround for Arduino 1.6.6... --> Khai báo trước nguyên mẫu hàm MQTT_connect() để tránh lỗi trình biên dịch cũ không tìm thấy hàm
void MQTT_connect();

// --- HÀM CẤU HÌNH HỆ THỐNG (Chạy một lần duy nhất khi khởi động mạch) ---
void setup() 
{
  Serial.begin(9600); // Mở cổng truyền thông nối tiếp Serial tốc độ 9600 để in thông tin debug lên máy tính
  delay(10); // Tạm dừng 10 mili-giây để ổn định cổng Serial
  
  pinMode(rel,OUTPUT); digitalWrite(rel,LOW); // Cấu hình chân rơ-le (GPIO 12) làm đầu ra (OUTPUT) và mặc định tắt nó đi (LOW)
  pinMode(LED_BUILTIN,OUTPUT); digitalWrite(LED_BUILTIN,LOW); // Cấu hình chân đèn LED tích hợp trên bo mạch làm đầu ra và mặc định tắt đi
  
  Serial.println(F("Adafruit MQTT demo")); // In dòng chữ giới thiệu demo chương trình lên máy tính

  // Connect to WiFi access point. --> Tiến hành kết nối vào điểm phát Wi-Fi
  Serial.println(); Serial.println();
  Serial.print("Connecting to ");
  Serial.println(WLAN_SSID);

  WiFi.begin(WLAN_SSID, WLAN_PASS); // Ra lệnh kết nối vào mạng Wi-Fi với tên và mật khẩu đã khai báo
  while (WiFi.status() != WL_CONNECTED) // Vòng lặp kiểm tra trạng thái, nếu chưa kết nối thành công...
  {
    delay(500); // Chờ 0.5 giây
    Serial.print("."); // In ra các dấu chấm liên tiếp để biểu thị trạng thái đang chờ đợi
  }
  Serial.println();

  Serial.println("WiFi connected"); // In thông báo đã kết nối Wi-Fi thành công
  Serial.println("IP address: "); Serial.println(WiFi.localIP()); // In địa chỉ IP cục bộ được cấp ra màn hình

  // Setup MQTT subscription for onoff feed. --> Đăng ký nhận dữ liệu từ các luồng (Feeds) trên mây
  mqtt.subscribe(&relay); // Đăng ký với Broker rằng: "Tôi muốn lắng nghe thay đổi từ luồng điều khiển relay"
  mqtt.subscribe(&led);   // Đăng ký với Broker rằng: "Tôi muốn lắng nghe thay đổi từ luồng điều khiển led"
  
  dht.begin(); // Kích hoạt cảm biến DHT22 bắt đầu đo đạc dữ liệu
}


// --- HÀM VÒNG LẶP CHÍNH (Chạy lặp lại vô hạn) ---
void loop() 
{
  // Ensure the connection to the MQTT server is alive... --> Gọi hàm kiểm tra kết nối MQTT ở bên dưới. 
  // Hàm này đảm bảo mạch luôn kết nối thành công tới Adafruit Cloud, nếu rớt mạng sẽ tự động kết nối lại.
  MQTT_connect();

  // --- KHỐI LẮNG NGHE LỆNH GỬI XUỐNG TỪ CLOUD (SUBSCRIBE LOOP) ---
  Adafruit_MQTT_Subscribe *subscription; // Khởi tạo một con trỏ cấu trúc dùng để chứa gói dữ liệu nhận về
  
  // Đọc xem có luồng nào vừa hạ lệnh xuống không, thời gian đợi tối đa (Timeout) là 5000 mili-giây (5 giây)
  while ((subscription = mqtt.readSubscription(5000))) 
  {
    // Trường hợp 1: Nếu gói dữ liệu nhận được thuộc về luồng điều khiển ĐÈN LED (led)
    if (subscription == &led) 
    {
      Serial.print(F("Got: ")); // In chữ "Got: " ra màn hình máy tính
      Serial.println((char *)led.lastread); // Ép kiểu dữ liệu nhận được sang dạng chuỗi ký tự (char*) và in ra (ví dụ: "ON")
      
      // So sánh chuỗi ký tự vừa đọc được (led.lastread) với chữ "ON" xem có khớp nhau không
      if(strcmp((char *)led.lastread, "ON") == 0) 
      {
        digitalWrite(LED_BUILTIN,HIGH); // Nếu khớp chữ "ON", xuất mức điện áp cao để bật đèn LED tích hợp trên mạch
        Serial.println("LED Turned ON"); // In dòng thông báo xác nhận lên màn hình máy tính
      }
      // So sánh chuỗi ký tự vừa đọc được với chữ "OFF" xem có khớp không
      if(strcmp((char *)led.lastread, "OFF") == 0)
      {
        digitalWrite(LED_BUILTIN,LOW); // Nếu khớp chữ "OFF", xuất mức điện áp thấp để tắt đèn LED tích hợp
        Serial.println("LED Turned OFF"); // In dòng thông báo xác nhận tắt LED lên máy tính
      }
    }
    
    // Trường hợp 2: Nếu gói dữ liệu nhận được thuộc về luồng điều khiển RƠ-LE (relay)
    if (subscription == &relay) 
    {
      Serial.print(F("Got: ")); // In chữ thông báo nhận lệnh ra màn hình máy tính
      Serial.println((char *)relay.lastread); // In chuỗi nội dung lệnh vừa nhận được của luồng relay
      
      // So sánh chuỗi ký tự vừa đọc được của relay với chữ "ON"
      if(strcmp((char *)relay.lastread, "ON") == 0) 
      {
        digitalWrite(rel,HIGH); // Nếu là "ON", kích chân GPIO 12 lên mức cao để BẬT rơ-le
        Serial.println("Relay Turned ON"); // In thông báo xác nhận bật Relay ra màn hình
      }
      // So sánh chuỗi ký tự vừa đọc được của relay với chữ "OFF"
      if(strcmp((char *)relay.lastread, "OFF") == 0)
      {
        digitalWrite(rel,LOW); // Nếu là "OFF", hạ chân GPIO 12 xuống mức thấp để TẮT rơ-le
        Serial.println("Relay Turned OFF"); // In thông báo xác nhận tắt Relay ra màn hình
      }
    }
  }

  // --- KHỐI ĐẨY DỮ LIỆU CẢM BIẾN LÊN CLOUD (PUBLISH) ---
  
  float h = dht.readHumidity(); // Đọc giá trị độ ẩm từ cảm biến và lưu vào biến số thực "h"
  float t = dht.readTemperature(); // Đọc giá trị nhiệt độ từ cảm biến và lưu vào biến số thực "t"
 
  Serial.print(F("\nSending Temperature value ")); // In thông báo chuẩn bị gửi nhiệt độ
  Serial.print(t); // In giá trị số thực nhiệt độ ra màn hình máy tính
  Serial.print("...");
  
  // Gọi hàm .publish(t) để nén số đo nhiệt độ và đẩy trực tiếp lên luồng "temperature" của Adafruit Cloud
  if (! temperature.publish(t)) // Nếu hàm trả về kết quả thất bại (Dấu chấm than đại diện cho logic phủ định)
  {
    Serial.println(F("Failed")); // In thông báo gửi dữ liệu nhiệt độ lên mây thất bại
  } 
  else // Ngược lại, nếu gửi thành công thành công
  {
    Serial.println(F("OK!")); // In thông báo gửi thành công tốt đẹp
  }
  
  delay(1500); // Tạm dừng mạch 1.5 giây để giãn cách thời gian gửi giữa các luồng (Tránh làm nghẽn hàng đợi của Cloud)
  
  Serial.print(F("\nSending Humidity value ")); // In thông báo chuẩn bị gửi độ ẩm
  Serial.print(h); // In giá trị số thực độ ẩm ra màn hình máy tính
  Serial.print("...");
  
  // Gọi hàm .publish(h) để nén số đo độ ẩm và đẩy lên luồng "humidity" của Adafruit Cloud
  if (! humidity.publish(h)) // Nếu gửi thất bại
  {
    Serial.println(F("Failed")); // In thông báo gửi dữ liệu độ ẩm thất bại
  } 
  else // Nếu gửi thành công
  {
    Serial.println(F("OK!")); // In thông báo gửi thành công tốt đẹp
  }
  Serial.println("*******************************************************************************************");
  
  delay(1500); // Tạm dừng mạch thêm 1.5 giây trước khi kết thúc một chu kỳ vòng lặp loop để quay lại từ đầu

  // ping the server... --> Khối chú thích mã nguồn dùng để gửi gói tin giữ kết nối (ping) đến server nếu mạch không gửi dữ liệu thường xuyên (hiện tại code này đang gửi dữ liệu liên tục nên phần ping này được khóa lại không dùng).
  /*
  if(! mqtt.ping()) {
    mqtt.disconnect();
  }
  */
}

// --- HÀM THỰC THI KẾT NỐI VÀ TỰ ĐỘNG KẾT NỐI LẠI VỚI SERVER MQTT ADAFRUIT ---
void MQTT_connect() 
{
  unsigned char ret; // Biến lưu trữ mã lỗi trả về từ hệ thống kết nối

  // Stop if already connected. --> Nếu mạch đã kết nối thành công từ trước rồi thì thoát hàm ngay lập tức
  if (mqtt.connected()) 
  {
    return; // Thoát khỏi hàm MQTT_connect, quay lại thực thi các lệnh tiếp theo trong vòng loop
  }

  Serial.print("Connecting to MQTT... "); // In thông báo bắt đầu tiến trình kết nối MQTT

  uint8_t retries = 3; // Thiết lập số lần thử kết nối lại tối đa là 3 lần nếu xảy ra sự cố lỗi
  
  // Vòng lặp thử kết nối. Hàm mqtt.connect() sẽ trả về giá trị bằng 0 nếu kết nối THÀNH CÔNG hoàn toàn.
  while ((ret = mqtt.connect()) != 0) 
  { // connect will return 0 for connected --> Chú thích: Hàm connect sẽ trả về số 0 khi đã kết nối
       Serial.println(mqtt.connectErrorString(ret)); // In chuỗi ký tự giải thích chi tiết mã lỗi kết nối ra màn hình máy tính
       Serial.println("Retrying MQTT connection in 5 seconds..."); // Thông báo sẽ thử lại sau 5 giây nữa
       mqtt.disconnect(); // Ngắt hẳn trạng thái kết nối lỗi hiện tại để dọn dẹp bộ nhớ mạng
       delay(5000);  // Tạm dừng 5 giây
       retries--; // Giảm số lần thử còn lại đi 1 đơn vị
       
       if (retries == 0) // Nếu đã thử hết cả 3 lần mà vẫn không kết nối được vào hệ thống Cloud
       {
         // basically die and wait for WDT to reset me --> Treo mạch tại đây và đợi bộ đếm Watchdog Timer tự khởi động lại phần cứng hoàn toàn
         while (1); // Vòng lặp vô hạn làm treo chương trình tại đây để bảo vệ hệ thống khỏi xung đột lệnh
       }
  }
  Serial.println("MQTT Connected!"); // In thông báo xác nhận đã kết nối thành công với Adafruit Cloud Broker!
}
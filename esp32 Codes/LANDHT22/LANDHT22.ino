/*********
   Rui Santos
   Complete project details at https://randomnerdtutorials.com  

   Modified by Amit Rana for online learning, https://kitflix.com
*********/
// --> Khối chú thích trên cùng: Ghi nhận tác giả gốc (Rui Santos) và người chỉnh sửa (Amit Rana) cho bài học Web Server đọc cảm biến.

// Import required libraries --> Chú thích: Nhúng các thư viện cần thiết vào chương trình
#include "WiFi.h"               // Nhúng thư viện cấu hình Wi-Fi để ESP32 kết nối mạng
#include "ESPAsyncWebServer.h" // Nhúng thư viện tạo Web Server bất đồng bộ
#include <Adafruit_Sensor.h>   // Nhúng thư viện cảm biến hợp nhất lớp đáy của Adafruit
#include <DHT.h>               // Nhúng thư viện chuyên dụng để đọc họ cảm biến DHT (DHT11, DHT22...)

// Replace with your network credentials --> Chú thích: Thay đổi thông tin Wi-Fi của bạn tại đây
const char* ssid = "Robotics Lab";     // Biến chuỗi chứa tên Wi-Fi (SSID) mà ESP32 sẽ bắt sóng
const char* password = "Robotics@321"; // Biến chuỗi chứa mật khẩu mạng Wi-Fi tương ứng

#define DHTPIN 27     // Định nghĩa hằng số DHTPIN bằng 27 (Khai báo chân dữ liệu DATA của cảm biến DHT22 nối vào chân GPIO 27)

#define DHTTYPE    DHT22     // Định nghĩa hằng số DHTTYPE là loại cảm biến DHT22 (Để thư viện nạp thuật toán tính toán đúng cho dòng chip này)

DHT dht(DHTPIN, DHTTYPE); // Khởi tạo một đối tượng cảm biến đặt tên là "dht", truyền vào tham số chân cắm (27) và loại chip (DHT22)

// Create AsyncWebServer object on port 80 --> Chú thích: Khởi tạo đối tượng Web Server chạy trên cổng mạng tiêu chuẩn 80
AsyncWebServer server(80);

// --- HÀM ĐỌC NHIỆT ĐỘ TỪ CẢM BIẾN (Trả về kiểu dữ liệu Chuỗi - String) ---
String readDHTTemperature() {
  // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor) --> Chú thích: Dữ liệu đọc được có thể cũ hơn 2 giây vì đây là cảm biến phản hồi chậm
  
  float t = dht.readTemperature(); // Gọi hàm readTemperature() để lấy giá trị nhiệt độ độ C và lưu vào biến số thực "t"
  
  // Check if any reads failed and exit early (to try again). --> Chú thích: Kiểm tra nếu việc đọc dữ liệu bị lỗi thì thoát sớm để thử lại sau
  if (isnan(t)) {    // Hàm isnan() kiểm tra xem biến "t" có phải là giá trị lỗi (Not a Number) hay không (ví dụ: lỏng dây, đứt dây)
    Serial.println("Failed to read from DHT sensor!"); // In thông báo lỗi ra màn hình máy tính để kiểm tra phần cứng
    return "--"; // Trả về chuỗi ký tự "--" để hiển thị lên giao diện Web thay cho giá trị số bị lỗi
  }
  else { // Nếu đọc dữ liệu thành công không có lỗi
    Serial.println(t); // In giá trị nhiệt độ thực tế vừa đọc được lên màn hình máy tính để debug
    return String(t); // Ép kiểu số thực "t" thành một chuỗi ký tự (String) rồi trả về cho nơi gọi hàm
  }
}

// --- HÀM ĐỌC ĐỘ ẨM TỪ CẢM BIẾN (Trả về kiểu dữ liệu Chuỗi - String) ---
String readDHTHumidity() {
  float h = dht.readHumidity(); // Gọi hàm readHumidity() để lấy giá trị độ ẩm phần trăm và lưu vào biến số thực "h"
  
  if (isnan(h)) { // Kiểm tra nếu dữ liệu độ ẩm trả về bị lỗi (Không phải là số hợp lệ)
    Serial.println("Failed to read from DHT sensor!"); // In thông báo lỗi ra cổng Serial Monitor trên máy tính
    return "--"; // Trả về chuỗi ký tự "--" báo lỗi lên giao diện web
  }
  else { // Nếu đọc dữ liệu thành công
    Serial.println(h); // In giá trị độ ẩm thực tế vừa đọc được lên màn hình máy tính để debug
    return String(h); // Ép kiểu số thực "h" thành chuỗi ký tự (String) rồi trả về cho nơi gọi hàm
  }
}

// --- ĐÂY LÀ NƠI CHỨA CODE HTML & JAVASCRIPT (GIAO DIỆN WEB HIỂN THỊ) ---
// Từ khóa PROGMEM ra lệnh lưu trữ chuỗi văn bản dài này vào bộ nhớ Flash của ESP32 nhằm tiết kiệm dung lượng RAM.
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1"> <link rel="stylesheet" href="https://use.fontawesome.com/releases/v5.7.2/css/all.css" integrity="sha384-fnmOCqbTlWIlj8LyTjo7mOUStjsKC4pOpQbqyi7RrhN7udi9RwhKkMHpvLbHG9Sr" crossorigin="anonymous">
  
  <style>
    /* Khối CSS trang trí phông chữ, cỡ chữ lớn và căn giữa toàn bộ văn bản cho trang web hiển thị đẹp */
    html { font-family: Arial; display: inline-block; margin: 0px auto; text-align: center; }
    h2 { font-size: 3.0rem; }
    p { font-size: 3.0rem; }
    .units { font-size: 1.2rem; }
    .dht-labels{ font-size: 1.5rem; vertical-align:middle; padding-bottom: 15px; }
  </style>
</head>
<body>
  <h2>Adafruti Huzzah32 DHT22 Server</h2> <p>
    <i class="fas fa-thermometer-half" style="color:#059e8a;"></i> <span class="dht-labels">Temperature</span> <span id="temperature">%TEMPERATURE%</span> <sup class="units">&deg;C</sup> </p>
  
  <p>
    <i class="fas fa-tint" style="color:#00add6;"></i> <span class="dht-labels">Humidity</span> <span id="humidity">%HUMIDITY%</span> <sup class="units">&percnt;</sup> </p>
</body>

<script>
// --- ĐOẠN CODE JAVASCRIPT CHẠY NGẦM TRÊN TRÌNH DUYỆT ĐIỆN THOẠI ĐỂ TỰ ĐỘNG CẬP NHẬT DỮ LIỆU ---

// Hàm setInterval thứ nhất: Tự động lặp lại một hành động sau mỗi khoảng thời gian 10000ms (tức là 10 giây)
setInterval(function ( ) {
  var xhttp = new XMLHttpRequest(); // Khởi tạo một yêu cầu HTTP ngầm (AJAX) để xin dữ liệu từ ESP32 mà không cần tải lại toàn bộ trang web
  xhttp.onreadystatechange = function() { // Thiết lập hàm lắng nghe phản hồi từ ESP32 gửi về
    if (this.readyState == 4 && this.status == 200) { // Nếu kết nối thành công và nhận được toàn bộ gói tin trả về
      // Tìm thẻ HTML có id="temperature" và thay thế nội dung bên trong của nó bằng dữ liệu chữ mà ESP32 vừa gửi qua mạng (this.responseText)
      document.getElementById("temperature").innerHTML = this.responseText;
    }
  };
  xhttp.open("GET", "/temperature", true); // Cấu hình yêu cầu ngầm lấy dữ liệu từ đường dẫn phụ "/temperature" của ESP32
  xhttp.send(); // Thực hiện phát lệnh gửi yêu cầu đi
}, 10000 ) ; // Thiết lập chu kỳ lặp lại là 10 giây một lần

// Hàm setInterval thứ hai: Tự động lặp lại hành động lấy độ ẩm sau mỗi 10 giây
setInterval(function ( ) {
  var xhttp = new XMLHttpRequest(); // Khởi tạo một yêu cầu HTTP ngầm (AJAX) mới để xin dữ liệu độ ẩm
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) { // Nếu nhận được phản hồi độ ẩm thành công từ ESP32
      // Tìm thẻ HTML có id="humidity" và thay thế nội dung của nó bằng giá trị độ ẩm mới nhận được từ ESP32
      document.getElementById("humidity").innerHTML = this.responseText;
    }
  };
  xhttp.open("GET", "/humidity", true); // Cấu hình yêu cầu ngầm lấy dữ liệu từ đường dẫn phụ "/humidity" của ESP32
  xhttp.send(); // Thực hiện phát lệnh gửi yêu cầu đi
}, 10000 ) ; // Thiết lập chu kỳ lặp lại là 10 giây một lần
</script>
</html>)rawliteral";


// Replaces placeholder with DHT values --> Chú thích: Hàm xử lý thay thế các biến giữ chỗ bằng giá trị thực tế của cảm biến
String processor(const String& var){
  // Khi người dùng truy cập trang chủ lần đầu tiên, ESP32 quét qua file HTML, gặp từ khóa giữ chỗ nào thì nhảy vào đây xử lý
  if(var == "TEMPERATURE"){ // Nếu tìm thấy từ khóa giữ chỗ %TEMPERATURE% trong file HTML
    return readDHTTemperature(); // Gọi hàm đọc nhiệt độ từ cảm biến thực tế để chèn vào vị trí đó trên trang web trước khi gửi đi
  }
  else if(var == "HUMIDITY"){ // Nếu tìm thấy từ khóa giữ chỗ %HUMIDITY% trong file HTML
    return readDHTHumidity(); // Gọi hàm đọc độ ẩm từ cảm biến thực tế để chèn vào vị trí đó trên trang web trước khi gửi đi
  }
  return String(); // Nếu không trùng khớp từ khóa nào, trả về một chuỗi ký tự rỗng
}


// --- HÀM KHỞI TẠO CẤU HÌNH (Chạy một lần duy nhất khi mạch khởi động) ---
void setup(){
  Serial.begin(9600); // Mở cổng Serial Monitor với tốc độ baud 9600 để in thông tin debug ra máy tính

  dht.begin(); // Kích hoạt phần cứng cho phép cảm biến DHT22 bắt đầu chu kỳ đo đạc dữ liệu
  
  // Connect to Wi-Fi --> Chú thích: Bắt đầu kết nối mạng Wi-Fi
  WiFi.begin(ssid, password); // Ra lệnh cho ESP32 bắt đầu bắt sóng và đăng nhập vào mạng Wi-Fi "Robotics Lab"
  while (WiFi.status() != WL_CONNECTED) // Vòng lặp kiểm tra liên tục, nếu trạng thái mạng vẫn chưa kết nối thành công...
  {
    delay(1000); // Tạm dừng chờ 1 giây
    Serial.println("Connecting to WiFi.."); // In dòng thông báo đang đợi kết nối lên màn hình máy tính
  }

  // Print ESP32 Local IP Address --> Chú thích: In địa chỉ IP cục bộ được Router cấp cho ESP32 ra cổng Serial
  Serial.println(WiFi.localIP()); // Người dùng lấy địa chỉ IP này gõ vào trình duyệt web điện thoại/máy tính để vào giao diện giám sát

  // --- CẤU HÌNH ĐỊNH TUYẾN WEB SERVER (Xác định các lối vào/đường dẫn của máy chủ) ---

  // Tuyến đường số 1: Truy cập trang chủ "/" (ví dụ: gõ IP 192.168.1.5)
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    // Gửi trang web chính (index_html) về trình duyệt dưới định dạng dữ liệu "text/html", đồng thời cho chạy qua hàm "processor" để nạp sẵn dữ liệu nhiệt độ/độ ẩm ban đầu
    request->send_P(200, "text/html", index_html, processor);
  });
  
  // Tuyến đường số 2: Đường dẫn phụ "/temperature" (Phục vụ cho đoạn Javascript ngầm trên điện thoại gọi lên xin dữ liệu định kỳ)
  server.on("/temperature", HTTP_GET, [](AsyncWebServerRequest *request){
    // Đọc nhiệt độ từ cảm biến, ép kiểu thành dạng text thuần (.c_str()) rồi gửi trực tiếp về cho Javascript xử lý, không gửi kèm giao diện trang web
    request->send_P(200, "text/plain", readDHTTemperature().c_str());
  });
  
  // Tuyến đường số 3: Đường dẫn phụ "/humidity" (Phục vụ cho đoạn Javascript ngầm trên điện thoại gọi lên xin dữ liệu định kỳ)
  server.on("/humidity", HTTP_GET, [](AsyncWebServerRequest *request){
    // Đọc độ ẩm từ cảm biến, ép kiểu thành dạng text thuần (.c_str()) rồi gửi trực tiếp về cho Javascript xử lý
    request->send_P(200, "text/plain", readDHTHumidity().c_str());
  });

  // Start server --> Chú thích: Kích hoạt Web Server bắt đầu mở cổng lắng nghe các yêu cầu kết nối
  server.begin();
}

// --- HÀM VÒNG LẶP CHÍNH ---
void loop()
{
  // Hàm loop được để trống hoàn toàn vì toàn bộ các hoạt động phản hồi trang web và xử lý dữ liệu AJAX ngầm 10 giây/lần 
  // đều được thư viện mạng quản lý tự động bằng các tiến trình ngắt chạy ngầm (Event-driven asynchronous) từ hàm setup().
}
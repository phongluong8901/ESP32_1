/*********
  Original Code Credit : Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp32-relay-module-ac-web-server/
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.

  I have modified the code by Rui to show a single Relay output and generate LOGIC HIGH on Switch ON condition the code
  which was written by Rui
  -- Amit Rana, Kitflix.com
*********/

/*********
   Original Code Credit : Rui Santos
   Complete project details at https://RandomNerdTutorials.com/esp32-relay-module-ac-web-server/
   
   The above copyright notice and this permission notice shall be included in all
   copies or substantial portions of the Software.

   I have modified the code by Rui to show a single Relay output and generate LOGIC HIGH on Switch ON condition the code
   which was written by Rui
   -- Amit Rana, Kitflix.com
*********/
// --> Khối chú thích trên cùng: Ghi nhận tác giả gốc (Rui Santos) và người chỉnh sửa (Amit Rana) để tạo Web Server điều khiển Relay.

// Import required libraries --> Chú thích: Nhúng các thư viện cần thiết
#include "WiFi.h" // Nhúng thư viện Wi-Fi để ESP32 có thể bắt sóng Wi-Fi trong nhà
#include "ESPAsyncWebServer.h" // Nhúng thư viện tạo Web Server bất đồng bộ (giúp xử lý nhiều yêu cầu web cùng lúc mà không bị treo mạch)

// Set to true to define Relay as Normally Open (NO) --> Chú thích: Đặt là true nếu dùng rơ-le thường mở
#define RELAY_NO    false // Định nghĩa hằng số RELAY_NO bằng false (Nghĩa là mạch đang dùng rơ-le kích ở mức Thường Đóng - NC)

// Set number of relays --> Chú thích: Đặt số lượng rơ-le sử dụng
#define NUM_RELAYS  2 // Định nghĩa hằng số NUM_RELAYS bằng 2 (Hệ thống có 2 Relay)

// Assign each GPIO to a relay --> Chú thích: Gán các chân GPIO cho từng rơ-le
int relayGPIOs[NUM_RELAYS] = {12, 13}; // Khai báo một mảng số nguyên chứa các chân điều khiển: Relay 1 nối chân 12, Relay 2 nối chân 13

// Replace with your network credentials --> Chú thích: Thay đổi thông tin mạng Wi-Fi của bạn tại đây
const char* ssid = "Robotics Lab"; // Biến chuỗi chứa tên Wi-Fi (SSID) mà ESP32 sẽ kết nối vào
const char* password = "Robotics@321"; // Biến chuỗi chứa mật khẩu của mạng Wi-Fi đó

const char* PARAM_INPUT_1 = "relay";  // Định nghĩa tên tham số truyền qua URL web để xác định đang điều khiển relay nào (ví dụ: ?relay=1)
const char* PARAM_INPUT_2 = "state";  // Định nghĩa tên tham số trạng thái truyền qua URL web (ví dụ: &state=1 là bật, &state=0 là tắt)

// Create AsyncWebServer object on port 80 --> Chú thích: Khởi tạo đối tượng Web Server chạy trên cổng mạng mặc định 80
AsyncWebServer server(80);

// --- ĐÂY LÀ NƠI CHỨA CODE HTML (GIAO DIỆN WEB) ---
// Từ khóa PROGMEM bắt ESP32 lưu đoạn text HTML này vào bộ nhớ Flash (bộ nhớ chương trình) thay vì bộ nhớ RAM để tiết kiệm không gian chạy mạch.
// Ký tự R"rawliteral( ... )rawliteral" là một tính năng của C++ giúp bạn viết chuỗi văn bản dài xuống dòng thoải mái mà không cần thêm ký hiệu xuống dòng \n.
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    /* Phần CSS bên dưới dùng để trang trí giao diện Web (màu sắc, kích thước, font chữ) */
    html {font-family: Arial; display: inline-block; text-align: center;}
    h2 {font-size: 3.0rem;}
    p {font-size: 3.0rem;}
    body {max-width: 600px; margin:0px auto; padding-bottom: 25px;}
    /* Tạo hiệu ứng nút gạt Toggle Switch trượt qua trượt lại bằng CSS */
    .switch {position: relative; display: inline-block; width: 120px; height: 68px} 
    .switch input {display: none}
    .slider {position: absolute; top: 0; left: 0; right: 0; bottom: 0; background-color: #ccc; border-radius: 34px}
    .slider:before {position: absolute; content: ""; height: 52px; width: 52px; left: 8px; bottom: 8px; background-color: #fff; -webkit-transition: .4s; transition: .4s; border-radius: 68px}
    input:checked+.slider {background-color: #2196F3} /* Khi bật nút gạt sẽ đổi sang màu xanh lam */
    input:checked+.slider:before {-webkit-transform: translateX(52px); -ms-transform: translateX(52px); transform: translateX(52px)} /* Hiệu ứng trượt nút */
  </style>
</head>
<body>
  <h2>Adafruit Huzzah32 Web Server</h2> %BUTTONPLACEHOLDER% 
  <script>
// Đoạn code JavaScript chạy ngầm trên trình duyệt điện thoại khi bạn bấm gạt nút bật/tắt
function toggleCheckbox(element) {
  var xhr = new XMLHttpRequest(); // Khởi tạo một yêu cầu HTTP ngầm (AJAX) gửi từ trình duyệt về ESP32 mà không làm tải lại toàn bộ trang web
  if(element.checked){ 
    xhr.open("GET", "/update?relay="+element.id+"&state=1", true); // Nếu gạt nút bật: Gửi lệnh ngầm tới URL: /update?relay=id_nút&state=1
  }
  else { 
    xhr.open("GET", "/update?relay="+element.id+"&state=0", true); // Nếu gạt nút tắt: Gửi lệnh ngầm tới URL: /update?relay=id_nút&state=0
  }
  xhr.send(); // Thực thi gửi gói tin đi
}
</script>
</body>
</html>
)rawliteral";


// Replaces placeholder with button section in your web page --> Chú thích: Hàm xử lý thay thế biến giữ chỗ bằng các nút bấm thực tế
String processor(const String& var){
  // Hàm này kiểm tra nếu trình duyệt yêu cầu nạp trang web, nó sẽ quét qua file HTML
  if(var == "BUTTONPLACEHOLDER"){ // Nếu tìm thấy từ khóa giữ chỗ %BUTTONPLACEHOLDER%
    String buttons =""; // Tạo một chuỗi rỗng để chứa code HTML của các nút bấm
    for(int i=1; i<=NUM_RELAYS; i++){ // Chạy vòng lặp từ 1 đến hết số lượng Relay (2 lần)
      String relayStateValue = relayState(i); // Lấy trạng thái hiện tại của relay (xem nó đang bật hay tắt để hiển thị nút tương ứng)
      
      // Ghép nối chuỗi HTML để tự động sinh ra các đoạn mã hiển thị tên Relay, chân GPIO và trạng thái nút gạt lên web
      buttons+= "<h4>Relay #" + String(i) + " - GPIO " + relayGPIOs[i-1] + "</h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"" + String(i) + "\" "+ relayStateValue +"><span class=\"slider\"></span></label>";
    }
    return buttons; // Trả về chuỗi HTML chứa đầy đủ các nút bấm để chèn vào trang web
  }
  return String(); // Nếu không khớp từ khóa, trả về chuỗi rỗng
}

// Hàm kiểm tra trạng thái GPIO của Relay để đồng bộ hiển thị lên giao diện Web xem nút đó có được "checked" (tích chọn) hay không
String relayState(int numRelay){
  if(RELAY_NO){ // Nếu cấu hình mạch là Thường Mở (true)
    if(digitalRead(relayGPIOs[numRelay-1])){ // Đọc chân vật lý, nếu chân ở mức HIGH
      return ""; // Trả về chuỗi rỗng (không tích chọn nút)
    }
    else {
      return "checked"; // Ngược lại nếu mức LOW thì trả về chữ "checked" để làm sáng nút trên web
    }
  }
  else { // Nếu cấu hình mạch là Thường Đóng (false - trường hợp của bạn)
    if(digitalRead(relayGPIOs[numRelay-1])){ // Nếu chân đang ở mức HIGH (đang bật)
      return "checked"; // Trả về chữ "checked" để hiển thị nút đang bật
    }
    else {
      return ""; // Trả về chuỗi rỗng (nút đang tắt)
    }
  }
  return "";
}

// --- HÀM KHỞI TẠO CẤU HÌNH HỆ THỐNG ---
void setup(){
  Serial.begin(9600); // Mở cổng Serial Monitor tốc độ 9600 để in thông tin debug
  
  pinMode(12,OUTPUT); // Đặt chân 12 (Relay 1) làm chân xuất tín hiệu
  digitalWrite(12,LOW); // Mặc định vừa bật mạch lên thì tắt Relay 1 (xuất mức 0V)

  pinMode(13,OUTPUT); // Đặt chân 13 (Relay 2) làm chân xuất tín hiệu
  digitalWrite(13,LOW); // Mặc định vừa bật mạch lên thì tắt Relay 2 (xuất mức 0V)
  
  // Connect to Wi-Fi --> Chú thích: Bắt đầu kết nối Wi-Fi
  WiFi.begin(ssid, password); // Ra lệnh cho ESP32 kết nối vào trạm phát Wi-Fi "Robotics Lab"
  while (WiFi.status() != WL_CONNECTED) // Trong khi trạng thái mạng chưa kết nối thành công thành công...
  {
    delay(1000); // Chờ 1 giây
    Serial.println("Connecting to WiFi.."); // In ra dòng chữ thông báo đang đợi kết nối
  }

  // Print ESP32 Local IP Address --> Chú thích: In địa chỉ IP nội bộ của ESP32 ra màn hình máy tính
  Serial.println(WiFi.localIP()); // Dùng địa chỉ IP này gõ vào trình duyệt điện thoại để vào trang web điều khiển

  // Route for root / web page --> Cấu hình định tuyến: Khi người dùng truy cập vào trang chủ "/"
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    // Gửi file HTML (index_html) về cho trình duyệt, đồng thời chạy qua hàm "processor" để tạo các nút bấm trước khi gửi đi
    request->send_P(200, "text/html", index_html, processor);
  });

  // Cấu hình định tuyến: Khi trình duyệt gửi yêu cầu ngầm tới đường dẫn "/update?relay=...&state=..."
  server.on("/update", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage;
    String inputParam;
    String inputMessage2;
    String inputParam2;
    
    // Kiểm tra xem trên URL gửi về có đủ 2 tham số "relay" và "state" hay không
    if (request->hasParam(PARAM_INPUT_1) & request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_1)->value(); // Trích xuất xem đang điều khiển nút mấy (ví dụ: "1") và gán vào biến
      inputParam = PARAM_INPUT_1;
      inputMessage2 = request->getParam(PARAM_INPUT_2)->value(); // Trích xuất trạng thái muốn thay đổi ("1" hoặc "0") và gán vào biến
      inputParam2 = PARAM_INPUT_2;
      
      if(RELAY_NO){ // Nếu rơ-le kiểu Thường Mở
        Serial.print("NO ");
        // Đảo trạng thái logic và xuất ra chân GPIO của relay tương ứng
        digitalWrite(relayGPIOs[inputMessage.toInt()-1], !inputMessage2.toInt());
      }
      else{ // Nếu rơ-le kiểu Thường Đóng (Mạch của bạn đang chạy khối xử lý này)
        Serial.print("NC ");
        // Ép kiểu chữ sang kiểu số nguyên (.toInt()) để ghi trực tiếp trạng thái logic (0 hoặc 1) ra chân GPIO vật lý của relay
        digitalWrite(relayGPIOs[inputMessage.toInt()-1], inputMessage2.toInt());
      }
    }
    else { // Nếu URL không có tham số hợp lệ
      inputMessage = "No message sent";
      inputParam = "none";
    }
    
    Serial.println(inputMessage + inputMessage2); // In kết quả debug ra màn hình máy tính (ví dụ: "11" nghĩa là Relay 1 bật)
    request->send(200, "text/plain", "OK"); // Phản hồi lại cho trình duyệt là "OK" để trình duyệt biết ESP32 đã xử lý xong
  });
  
  // Start server --> Chú thích: Bật Web Server lên để chính thức hoạt động đón nhận các kết nối mạng
  server.begin();
}
  
void loop() {
  // Hàm loop để trống hoàn toàn vì thư viện ESPAsyncWebServer chạy ngầm dựa trên cơ chế ngắt phần cứng (Event-driven). 
  // Mọi yêu cầu kết nối Web hay bấm nút sẽ tự động kích hoạt xử lý ở hàm setup() bên trên mà không cần viết code vào vòng lặp loop.
}


#
// Khi bạn nạp đoạn code này vào ESP32, biến con chip này thành một "máy chủ". Khi bạn lấy điện thoại hoặc máy tính kết nối cùng mạng Wi-Fi và gõ địa chỉ IP của ESP32, ESP32 sẽ bắn toàn bộ đoạn code HTML này về trình duyệt của điện thoại/máy tính. Trình duyệt sẽ đọc đống HTML đó để hiển thị lên giao diện Web có các nút nhấn (như hình dưới đây) để bạn bấm bật/tắt Relay từ xa qua giao diện trực quan.

---
// Tư duy của bạn hoàn toàn chính xác về mặt kiến trúc hệ thống lớn (Production). Đúng là trong các sản phẩm thực tế thương mại, người ta luôn tách biệt: ESP32 làm nhiệm vụ ở Edge (đọc cảm biến, điều khiển cơ cấu chấp hành), còn Web/App sẽ giao tiếp với Server trên Cloud, rồi Cloud mới ra lệnh xuống ESP32.

// 1. ESP32 làm Web Server có bị ảnh hưởng tốc độ và xử lý không?
// CÓ, bị ảnh hưởng rất lớn nếu hệ thống phình to.

// Khi ESP32 vừa phải gánh nhiệm vụ đọc cảm biến/actuator, vừa phải làm Web Server, nó sẽ gặp các vấn đề sau:

// Nghẽn băng thông và RAM: Mỗi khi bạn mở trình duyệt vào web, ESP32 phải dùng RAM để tải đoạn code HTML, CSS, JavaScript lên rồi "bắn" qua mạng Wi-Fi. Bộ nhớ RAM của ESP32 rất nhỏ (chỉ khoảng 520 KB). Nếu chỉ có 1 người vào bật/tắt đèn thì mạch chạy mượt. Nhưng nếu cùng lúc có 3 - 5 thiết bị (điện thoại của bạn, của vợ, của con) cùng mở trang web đó lên, ESP32 sẽ lập tức bị hết RAM (Out of Memory), dẫn đến đơ mạch, treo luôn nhiệm vụ đọc cảm biến.

// Ảnh hưởng tốc độ phản hồi: Con chip ESP32 là vi xử lý lõi kép (Dual-core). Khi bạn dùng thư viện mạng thông thường, nếu chip đang bận xử lý gửi file HTML nặng cho điện thoại, nó sẽ phải tạm hoãn hoặc làm chậm lại việc đọc các cảm biến thời gian thực hoặc điều khiển động cơ.

// Tuy nhiên, tại sao đoạn code trên chạy vẫn mượt? Vì đoạn code đó dùng thư viện ESPAsyncWebServer (Server bất đồng bộ). Thư viện này chạy bằng cơ chế ngắt phần cứng, nó chỉ xử lý khi có người bấm nút, thời gian còn lại nó giải phóng chip nên đỡ lag hơn Server truyền thống.

// #---
// Kịch bản 1: Cấu hình thiết bị lần đầu (Wi-Fi Manager) - Bắt buộc phải có
// Khi bạn bán một thiết bị IoT cho khách hàng, làm sao con ESP32 biết được tên và mật khẩu Wi-Fi nhà khách hàng để kết nối?

// Cách giải quyết: Vừa cấp điện lần đầu, ESP32 sẽ tự phát ra một mạng Wi-Fi riêng (Chế độ Access Point) và chạy một Web Server cấu hình. Khách hàng lấy điện thoại bắt vào Wi-Fi đó, một trang Web hiện ra để họ nhập tên/pass Wi-Fi nhà họ. Nhập xong, ESP32 lưu vào bộ nhớ, tắt Web Server đó đi và kết nối vào Wi-Fi nhà khách hàng.

// Kịch bản 2: Hệ thống chạy Offline hoàn toàn (Không có Internet)
// Nếu bạn làm một chiếc xe Smart Car mang ra sân vận động chơi, hoặc một hệ thống máy móc đặt ở vùng núi không có mạng Internet/Cloud.

// Lúc này, ESP32 tự phát Wi-Fi, điện thoại kết nối vào và dùng Web Server cục bộ này để điều khiển xe/máy ngay tại chỗ mà không cần bất kỳ hạ tầng mạng nào khác.

// Kịch bản 3: Làm Prototype / Học tập làm quen
// Mô hình này cực kỳ dễ làm, không cần bạn phải tốn tiền thuê Server Cloud, không cần viết code Backend phức tạp (như FastAPI/NestJS), chỉ cần đúng 1 con ESP32 là vừa có cả phần cứng lẫn giao diện web điều khiển để test nhanh tính năng.

// #---
// Cách 1: Mô hình "App Tự Gánh Giao Diện" (Khuyên dùng cho Mobile App)
// Đây là cách tối ưu nhất khi bạn làm App di động (bằng Flutter, React Native) kết nối với ESP32 chạy offline.

// Bản chất: Bạn không lưu bất kỳ dòng code HTML, CSS nào trên ESP32 nữa. Toàn bộ giao diện đẹp mắt, nút bấm, đồ thị đều được lập trình và compile sẵn nằm ngay bên trong file cài đặt của App di động trên điện thoại.

// Cơ chế hoạt động: 1. Điện thoại bắt Wi-Fi do ESP32 phát ra (hoặc cùng cắm vào 1 cục Router offline không có internet).
// 2. Khi bạn mở App trên điện thoại, giao diện load từ chính bộ nhớ điện thoại (siêu nhanh, mượt).
// 3. Khi bạn bấm nút "Bật Đèn", App chỉ gửi duy nhất một chuỗi byte siêu ngắn (hoặc một chuỗi JSON nhỏ xíu) qua giao thức WebSocket hoặc HTTP POST tới ESP32, ví dụ: {"relay": 1, "state": 1}.
// 4. ESP32 chỉ mất vài micro-giây để đọc chuỗi byte này, kích chân GPIO rồi phản hồi lại chữ OK.

// Kết quả: ESP32 được giải phóng hoàn toàn bộ nhớ RAM và Flash. Nó không phải xử lý file giao diện, tốc độ phản hồi lệnh điều khiển gần như là tức thời (Realtime).

// Cách 2: Dùng Mini PC / Raspberry Pi làm Local Server (Mô hình Gateway)
// Nếu hệ thống offline của bạn lớn hơn (ví dụ: nhà thông minh chạy offline, hoặc nhà xưởng tự động hóa cục bộ) có nhiều thiết bị và nhiều người cùng điều khiển một lúc:

// Bản chất: Bạn sắm thêm một thiết bị làm "Đội trưởng" đặt tại chỗ, ví dụ một chiếc Mini PC cũ, một chiếc PC chạy Server AI Local của bạn, hoặc một con Raspberry Pi. Thiết bị này sẽ cài MQTT Broker (Mosquitto) và Backend Server (FastAPI, Node-RED, hoặc Home Assistant).

// Cơ chế hoạt động:

// Toàn bộ giao diện Web/App và cơ sở dữ liệu (Database) sẽ được lưu trữ và xử lý bởi con PC/Raspberry Pi này (vì nó có RAM vài GB đến vài chục GB, thừa sức cân hàng trăm người vào một lúc).

// Các con ESP32 lúc này đóng đúng vai trò thợ săn dữ liệu: Đọc cảm biến xong là bắn dữ liệu qua MQTT về cho PC, và đứng đợi PC ra lệnh xuống.

// Người dùng khi muốn điều khiển sẽ truy cập vào IP của con PC/Raspberry Pi chứ không truy cập vào ESP32.

// Kết quả: Hệ thống chạy offline cực kỳ chuyên nghiệp, lưu trữ được dữ liệu lịch sử nhiều năm, giao diện kéo thả mượt mà, nhiều người dùng thoải mái mà ESP32 thì vẫn nhẹ tênh.

// Cách 3: Đưa file Giao diện vào thẻ nhớ MicroSD cắm ngoài của ESP32
// Nếu bạn vẫn bắt buộc phải làm theo kiểu: "Tôi muốn ai cầm điện thoại kết nối vào Wi-Fi của ESP32, quét mã QR một cái là tự bật ra trang Web điều khiển (không bắt họ cài App), nhưng giao diện web phải đẹp, chứa nhiều hình ảnh, mà ESP32 không bị tràn RAM".

// Bản chất: Bạn mua thêm một module khe cắm thẻ nhớ MicroSD giá vài chục nghìn kết nối với ESP32 qua giao tiếp SPI.

// Cơ chế hoạt động: Bạn copy toàn bộ các file index.html, style.css, script.js, hình ảnh logo vào thẻ nhớ rồi cắm vào mạch. Khi có người truy cập Web, thư viện ESP32 sẽ đọc trực tiếp dữ liệu từ thẻ nhớ theo từng luồng nhỏ (Stream) để đẩy về trình duyệt điện thoại, chứ không nạp toàn bộ file vào RAM nữa.

// Kết quả: Giải quyết được bài toán dung lượng bộ nhớ Flash của chip bị giới hạn, cho phép bạn làm những trang web offline cực kỳ hoành tráng.
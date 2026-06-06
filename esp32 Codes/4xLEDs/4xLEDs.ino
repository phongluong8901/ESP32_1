// --- KHAI BÁO CÁC BIẾN CHÂN LỆNH (Định nghĩa chân cắm phần cứng) ---

int led1 = 12; // Tạo một biến số nguyên tên led1 và gán giá trị bằng 12 (Định nghĩa đèn LED số 1 nối vào chân GPIO 12)
int led2 = 27; // Tạo một biến số nguyên tên led2 và gán giá trị bằng 27 (Định nghĩa đèn LED số 2 nối vào chân GPIO 27)
int led3 = 33; // Tạo một biến số nguyên tên led3 và gán giá trị bằng 33 (Định nghĩa đèn LED số 3 nối vào chân GPIO 33)
int led4 = 15; // Tạo một biến số nguyên tên led4 và gán giá trị bằng 15 (Định nghĩa đèn LED số 4 nối vào chân GPIO 15)


// --- HÀM CẤU HÌNH (Hàm này chỉ chạy DUY NHẤT một lần khi mạch khởi động) ---

void setup() 
{
  // put your setup code here, to run once: --> Đây là dòng chú thích mặc định: "Đặt code cấu hình của bạn tại đây để chạy một lần"
  
  pinMode(led1, OUTPUT); // Cấu hình chân led1 (GPIO 12) hoạt động ở chế độ OUTPUT (Đầu ra để xuất điện áp điều khiển LED)
  pinMode(led2, OUTPUT); // Cấu hình chân led2 (GPIO 27) hoạt động ở chế độ OUTPUT (Đầu ra để xuất điện áp điều khiển LED)
  pinMode(led3, OUTPUT); // Cấu hình chân led3 (GPIO 33) hoạt động ở chế độ OUTPUT (Đầu ra để xuất điện áp điều khiển LED)
  pinMode(led4, OUTPUT); // Cấu hình chân led4 (GPIO 15) hoạt động ở chế độ OUTPUT (Đầu ra để xuất điện áp điều khiển LED)
}


// --- HÀM VÒNG LẶP CHÍNH (Hàm này sẽ lặp đi lặp lại vô hạn khi mạch hoạt động) ---

void loop() 
{
  // put your main code here, to run repeatedly: --> Đây là dòng chú thích mặc định: "Đặt code chính của bạn tại đây để chạy lặp lại liên tục"
  
  // --- BƯỚC 1: BẬT SÁNG TẤT CẢ ĐÈN LED ---
  digitalWrite(led1, HIGH); // Xuất mức điện áp cao (3.3V hoặc 5V tùy mạch) ra chân led1, làm cho đèn LED 1 BẬT SÁNG
  digitalWrite(led2, HIGH); // Xuất mức điện áp cao (3.3V hoặc 5V tùy mạch) ra chân led2, làm cho đèn LED 2 BẬT SÁNG
  digitalWrite(led3, HIGH); // Xuất mức điện áp cao (3.3V hoặc 5V tùy mạch) ra chân led3, làm cho đèn LED 3 BẬT SÁNG
  digitalWrite(led4, HIGH); // Xuất mức điện áp cao (3.3V hoặc 5V tùy mạch) ra chân led4, làm cho đèn LED 4 BẬT SÁNG
  
  delay(500);               // Tạm dừng chương trình trong vòng 500 mili-giây (tức là 0.5 giây), giữ nguyên trạng thái sáng của 4 LED
  

  // --- BƯỚC 2: TẮT TẤT CẢ ĐÈN LED ---
  digitalWrite(led1, LOW);  // Xuất mức điện áp thấp (0V / GND) ra chân led1, làm cho đèn LED 1 TẮT
  digitalWrite(led2, LOW);  // Xuất mức điện áp thấp (0V / GND) ra chân led2, làm cho đèn LED 2 TẮT
  digitalWrite(led3, LOW);  // Xuất mức điện áp thấp (0V / GND) ra chân led3, làm cho đèn LED 3 TẮT
  digitalWrite(led4, LOW);  // Xuất mức điện áp thấp (0V / GND) ra chân led4, làm cho đèn LED 4 TẮT
  
  delay(500);               // Tạm dừng chương trình trong vòng 500 mili-giây (0.5 giây), giữ nguyên trạng thái tắt của 4 LED
  
  // Sau dòng này, chương trình sẽ tự động quay ngược trở lại đầu hàm loop() để lặp lại chu kỳ Bật -> Chờ -> Tắt -> Chờ (Tạo hiệu ứng chớp tắt đồng loạt liên tục).
}
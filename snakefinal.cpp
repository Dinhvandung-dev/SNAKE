#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <conio.h>
#include <ctime>

using namespace std;

void gotoxy(int column, int line);

struct Point {
    int x, y;
};

// Cố định kích thước khung
const int WIDTH = 50;
const int HEIGHT = 20;

void VeKhung() {
    for (int i = 0; i <= WIDTH; i++) {
        gotoxy(i, 0); cout << char(219);      // Viền trên
        gotoxy(i, HEIGHT); cout << char(219); // Viền dưới
    }
    for (int i = 0; i <= HEIGHT; i++) {
        gotoxy(0, i); cout << char(219);      // Viền trái
        gotoxy(WIDTH, i); cout << char(219);  // Viền phải
    }
}

class CONRAN {
public:
    Point A[100];
    int DoDai;
    Point Moi;
    int speed;

    CONRAN() {
        DoDai = 3;
        // Khởi tạo rắn ở giữa màn hình
        A[0] = {10, 10}; 
        A[1] = {9, 10};
        A[2] = {8, 10};
        speed = 150; // Tốc độ ban đầu (ms)
        TaoMoi();
    }

    void TaoMoi() {
        bool trung;
        do {
            trung = false;
            // Tạo mồi ngẫu nhiên bên trong khung
            Moi.x = rand() % (WIDTH - 1) + 1;
            Moi.y = rand() % (HEIGHT - 1) + 1;
            
            // Kiểm tra xem mồi có đè lên thân rắn không
            for (int i = 0; i < DoDai; i++) {
                if (A[i].x == Moi.x && A[i].y == Moi.y) {
                    trung = true;
                    break;
                }
            }
        } while (trung);
        
        // Vẽ mồi
        gotoxy(Moi.x, Moi.y);
        cout << "*";
    }

    // Trả về vị trí đuôi cũ để hàm main xóa đi (chống giật màn hình)
    Point DiChuyen(int Huong) {
        Point tail = A[DoDai - 1]; 
        
        // Kéo các đốt thân theo sau
        for (int i = DoDai - 1; i > 0; i--)
            A[i] = A[i - 1];

        // Điều hướng đầu rắn
        if (Huong == 0) A[0].x++; // Phải
        if (Huong == 1) A[0].y++; // Xuống
        if (Huong == 2) A[0].x--; // Trái
        if (Huong == 3) A[0].y--; // Lên
        
        return tail;
    }

    void Ve(Point tail) {
        // Xóa đuôi cũ bằng khoảng trắng
        gotoxy(tail.x, tail.y);
        cout << " ";

        // Vẽ đầu mới
        gotoxy(A[0].x, A[0].y);
        cout << "O";

        // Biến đầu cũ thành thân
        gotoxy(A[1].x, A[1].y);
        cout << "o";
    }

    void KiemTraAnMoi() {
        if (A[0].x == Moi.x && A[0].y == Moi.y) {
            DoDai++;                 // Dài ra
            if (speed > 50) speed -= 5; // Tăng tốc độ (giảm thời gian delay)
            Beep(1500, 50);          // Phát âm thanh bíp ngắn khi ăn mồi
            TaoMoi();                // Tạo mồi mới
        }
    }

    bool KiemTraChet() {
        // Rắn đụng tường
        if (A[0].x == 0 || A[0].x == WIDTH || A[0].y == 0 || A[0].y == HEIGHT)
            return true;
            
        // Rắn cắn trúng đuôi (đụng thân)
        for (int i = 1; i < DoDai; i++) {
            if (A[0].x == A[i].x && A[0].y == A[i].y)
                return true;
        }
        return false;
    }
};

int main() {
    srand(time(0)); // Hạt giống random dựa trên thời gian thực
    
    // Ẩn con trỏ nhấp nháy trên Console cho UI gọn gàng
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

    VeKhung();
    CONRAN r;
    int Huong = 0; // Mặc định đi sang phải
    char t;

    // Vẽ toàn bộ rắn lần đầu tiên
    for(int i = 0; i < r.DoDai; i++) {
        gotoxy(r.A[i].x, r.A[i].y);
        cout << (i == 0 ? "O" : "o");
    }

    while (true) {
        if (kbhit()) {
            t = getch();
            // Thêm logic để rắn không thể đi lùi ngược lại ngay lập tức (sẽ tự cắn mình)
            if (t == 'a' && Huong != 0) Huong = 2;
            if (t == 'w' && Huong != 1) Huong = 3;
            if (t == 'd' && Huong != 2) Huong = 0;
            if (t == 's' && Huong != 3) Huong = 1;
        }

        Point tail = r.DiChuyen(Huong); // Cập nhật tọa độ
        
        if (r.KiemTraChet()) {
            Beep(500, 1000); // Âm thanh trầm, dài báo hiệu Game Over
            gotoxy(WIDTH / 2 - 5, HEIGHT / 2);
            cout << "GAME OVER!";
            break;
        }

        r.KiemTraAnMoi(); 
        r.Ve(tail); // Cập nhật hình ảnh

        Sleep(r.speed); // Điều khiển tốc độ game
    }
    
    // Đẩy con trỏ xuống dưới cùng để kết thúc chương trình không bị đè chữ
    gotoxy(0, HEIGHT + 2); 
    return 0;
}

// Hàm di chuyển con trỏ trong Console API
void gotoxy(int column, int line) {
    COORD coord;
    coord.X = column;
    coord.Y = line;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
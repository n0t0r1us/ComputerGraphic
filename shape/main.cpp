#include <stdio.h> //printf, scanf,...
#include <graphics.h> //triangle, circle, square,...
#include <stdlib.h> //itoa function: convert integer to ascii

// Khai báo prototype
void GUI_init(); //ham khoi tao giao dien
void mouse(); //ham xu ly su kien chuot
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3); //ham ve tam giac
void draw_midpoint_circle(int xc, int yc, int r); //ham ve hinh tron
void draw_square(int x, int y, int side_length); //ham ve hinh vuong
void draw_diamond(int x, int y, int side_length); //ham ve hinh thoi
void fill_color(int x, int y, int fill_color, int boundary_color); //ham to mau cho hinh

// Khai báo bien toàn cuc
int enable_click = 1; //bien de kiem tra xem co cho phep click chuot ko 
int current_color = WHITE; // Màu hien tai cho hinh ve
enum Shape { NONE, TRIANGLE, CIRCLE, SQUARE, DIAMOND } current_shape = NONE; // Bien luu tru hinh hien tai

// Hàm ve tam giác voi cac toa do dinh
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    setcolor(WHITE); //dat vien la mau trang
    line(x1, y1, x2, y2); //ve canh thu nhat cua tam giac
    line(x2, y2, x3, y3); //canh thu 2
    line(x3, y3, x1, y1); //canh thu 3
}

// Hàm ve hình tròn bang thuat toan midpoint
void draw_midpoint_circle(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r; //gia tri quyet dinh ban dau
    while (x <= y) {
    	//ve cac diem doi xung qua tam(xc, yc)
        putpixel(xc + x, yc + y, WHITE);
        putpixel(xc - x, yc + y, WHITE);
        putpixel(xc + x, yc - y, WHITE);
        putpixel(xc - x, yc - y, WHITE);
        putpixel(xc + y, yc + x, WHITE);
        putpixel(xc - y, yc + x, WHITE);
        putpixel(xc + y, yc - x, WHITE);
        putpixel(xc - y, yc - x, WHITE);
        //cap nhat cac gia tri p va toa do x, y
        if (p < 0) {
            p += 2 * x + 3;
        } else {
            p += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

// Hàm ve hình vuông voi toa do tam va do dai canh
void draw_square(int x, int y, int side_length) {
    int half_side = side_length / 2; //tinh nua do dai canh
    setcolor(WHITE); //dat vien la mau trang
    rectangle(x - half_side, y - half_side, x + half_side, y + half_side);//ve hinh chu nhat
}

// Hàm ve hình thoi voi toa do tam va do dai canh
void draw_diamond(int x, int y, int side_length) {
    int half_side = side_length / 2; //tinh nua do dai canh
    setcolor(WHITE); //dat vien mau trang
    //ve cac duong cheo cua hinh thoi
    line(x, y - half_side, x + half_side, y); //ve canh 1
    line(x + half_side, y, x, y + half_side); //ve canh 2
    line(x, y + half_side, x - half_side, y); //ve canh 3
    line(x - half_side, y, x, y - half_side); //ve canh 4
}

// Hàm tô màu cho hinh voi toa do diem bat dau, mau to va mau vien
void fill_color(int x, int y, int fill_color, int boundary_color) {
    setcolor(boundary_color); //dat mau vien
    setfillstyle(SOLID_FILL, fill_color); //thiet lap kieu to va mau to
    floodfill(x, y, boundary_color); //to mau tu diem (x, y) voi mau vien la boundary_color
}

// Hàm khoi tao giao dien GUI
void GUI_init() {
    // Style button
    setcolor(WHITE);
    setlinestyle(0, 1, 3); //thiet lap kieu duong ke
    rectangle(10, 10, 550, 370); //ve khung chinh

    // Tam giác button
    rectangle(580, 30, 680, 70);
    settextstyle(2, 0, 7); //thiet lap kieu
    outtextxy(590, 40, "Triangle");

    // Hình tròn button
    rectangle(580, 90, 680, 130);
    settextstyle(2, 0, 7);
    outtextxy(590, 100, "Circle");

    // Hình vuông button
    rectangle(580, 150, 680, 190);
    settextstyle(2, 0, 7);
    outtextxy(590, 160, "Square");

    // Hình thoi button
    rectangle(580, 210, 680, 250);
    settextstyle(2, 0, 7);
    outtextxy(590, 220, "Diamond");

    // Nút tô màu
    rectangle(580, 280, 680, 320);
    settextstyle(2, 0, 7);
    outtextxy(590, 290, "Fill Color");

    // Nút xóa hình
    rectangle(580, 330, 680, 370);
    settextstyle(2, 0, 7);
    outtextxy(590, 340, "Reset");

    // Thêm dai màu voi 15 mau khac nhau
    int colors[15] = {BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHTGRAY, DARKGRAY, LIGHTBLUE, LIGHTGREEN, LIGHTCYAN, LIGHTRED, LIGHTMAGENTA, YELLOW};
    for (int i = 0; i < 15; i++) {
        setcolor(colors[i]);
        setfillstyle(SOLID_FILL, colors[i]);
        bar(20 + i * 30, 380, 40 + i * 30, 400); //ve dai mau
    }

    // about me
    settextstyle(2, 0, 5);
    outtextxy(550, 400, "Ten: PhanNguyenDinhVu");
    outtextxy(560, 420, "MSSV: 61131562");
}

// Hàm xu lý su kien chuot
void mouse() {
    int x_mouse;
    int y_mouse;
    while (enable_click) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            getmouseclick(WM_LBUTTONDOWN, x_mouse, y_mouse);

            // kiem tra xem co chon o mau nao ko
            for (int i = 0; i < 15; i++) {
                if (x_mouse > 20 + i * 30 && x_mouse < 40 + i * 30 && y_mouse > 380 && y_mouse < 400) {
                    current_color = i + 1; //cap nhat mau hien tai
                    break;
                }
            }
			//kiem tra va ve hinh tam giac
            if (x_mouse > 580 && x_mouse < 680 && y_mouse > 30 && y_mouse < 70) {
                printf("Drawing Triangle...");
                draw_triangle(100, 100, 200, 100, 150, 200); //ve tam giac
                current_shape = TRIANGLE; //cap nhat hinh hien tai la tam giac
            }
            //kiem tra va ve hinh tron
            if (x_mouse > 580 && x_mouse < 680 && y_mouse > 90 && y_mouse < 130) {
                printf("Drawing Circle...");
                draw_midpoint_circle(300, 200, 50); //ve hinh tron
                current_shape = CIRCLE; //cap nhat hinh hien tai la hinh tron
            }
            //kiem tra va ve hinh vuong
            if (x_mouse > 580 && x_mouse < 680 && y_mouse > 150 && y_mouse < 190) {
                printf("Drawing Square...");
                draw_square(350, 70, 100); //ve hinh vuong
                current_shape = SQUARE; //cap nhat hinh hien tai la hinh vuong
            }
            //kiem tra va ve hinh thoi
            if (x_mouse > 580 && x_mouse < 680 && y_mouse > 210 && y_mouse < 250) {
                printf("Drawing Diamond...");
                draw_diamond(450, 200, 100); //ve hinh thoi
                current_shape = DIAMOND; //cap nhat hinh hien tai la hinh thoi
            }
            //kiem tra va to mau
            if (x_mouse > 580 && x_mouse < 680 && y_mouse > 280 && y_mouse < 320) {
                printf("Filling Color...");
                //to mau cho hinh hien tai
                if (current_shape == TRIANGLE) {
                    fill_color(150, 150, WHITE, WHITE);
                } else if (current_shape == CIRCLE) {
                    fill_color(300, 200, WHITE, WHITE);
                } else if (current_shape == SQUARE) {
                    fill_color(350, 70, WHITE, WHITE);
                } else if (current_shape == DIAMOND) {
                    fill_color(450, 200, WHITE, WHITE);
                }
            }
            // doi mau hinh ve khi click vao trong hinh
            if (current_shape != NONE && x_mouse > 10 && x_mouse < 550 && y_mouse > 10 && y_mouse < 370) {
                fill_color(x_mouse, y_mouse, current_color, WHITE);
            }
            //kiem tra va xoa hinh
            if (x_mouse > 580 && x_mouse < 680 && y_mouse > 330 && y_mouse < 370) {
                printf("Resetting...");
                cleardevice(); //xoa toan bo man hinh
                GUI_init(); //khoi tao lai giao dien
                current_shape = NONE; //dat hinh hien tai ve none
            }
        }
        //kiem tra su kien click chuot phai de thoat
        if (ismouseclick(WM_RBUTTONDOWN)) {
            getmouseclick(WM_RBUTTONDOWN, x_mouse, y_mouse);
            printf("\nExiting...");
            break;
        }
        delay(100); //giam tai CPU
    }
}

// Chuong trình chính
int main() {
    initwindow(700, 500); //khoi tao cua so do hoa voi kich thuoc 700x500
    GUI_init(); //khoi tao giao dien
    mouse(); //xu ly su kien chuot
    getch(); //cho nguoi dung nhan phim
    return 0; //ket thuc chuong trinh
}


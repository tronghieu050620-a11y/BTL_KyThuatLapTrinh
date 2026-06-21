#include <iostream>
#include "cautruc.h"
#include "tienich.h"
#include "nghiepvu.h"

using namespace std;

int main() {
    docFileSanPham();
    docFileKhachHang();
    docFileHoaDon();
    
    int luaChon;
    while (true) {
    	cout << "\n==============================================" << endl;
        cout << "     HE THONG QUAN LY BAN HANG        " << endl;
        cout << "==============================================" << endl;
        cout << "1. Xem danh sach San Pham" << endl;
        cout << "2. Them San Pham moi" << endl;
        cout << "3. Sua thong tin San Pham" << endl;
        cout << "4. Xoa San Pham khoi danh muc" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "5. Xem danh sach Khach Hang" << endl;
        cout << "6. Them Khach Hang moi" << endl;
        cout << "7. Sua thong tin Khach Hang" << endl;
        cout << "8. Xoa Khach Hang khoi danh ba" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "9. Lap Hoa Don ban hang moi" << endl;
        cout << "10. Thong ke doanh thu theo Ngay/Thang" << endl;
        cout << "11. Thong ke Top 10 mat hang ban chay" << endl;
        cout << "0. LUU DU LIEU VA THOAT CHUONG TRINH" << endl;
        cout << "==============================================" << endl;
        
        luaChon = nhapSoNguyen("Nhap lua chon cua ban (0-11): ");
 
        
        // Xu ly nhanh thoat chuong trinh an toan
        if (luaChon == 0) {
            ghiFileSanPham();
            ghiFileKhachHang();
            ghiFileHoaDon();
            cout << "\nDa dong bo va luu vinh vien du lieu vao cac file text!" << endl;
            cout << "Cam on ban da su dung chuong trinh. Tam biet!" << endl;
            cout << "\nNhan Enter de dong cua so...";
            cin.get(); // Giu man hinh lai de nguoi dung doc thong bao phien lam viec ket thuc
            break;
        }
        
        switch (luaChon) {
            case 1:
                xemDanhSachSanPham();
                break;
            case 2:
                themSanPham();
                break;
            case 3:
                suaSanPham();
                break;
            case 4:
                xoaSanPham();
                break;
            case 5:
                xemDanhSachKhachHang();
                break;
            case 6:
                themKhachHang();
                break;
            case 7:
                suaKhachHang();
                break;
            case 8:
                xoaKhachHang();
                break;
            case 9:
                lapHoaDon();
                break;
            case 10:
                thongKeDoanhThu();
                break;
            case 11:
                thongKeTop10BestSellers();
                break;
            default:
                cout << "Loi: Lua chon khong hop le! Vui long nhap tu 0 den 11." << endl;
                break;
        }
        
        // Tam dung man hinh de nguoi dung xem ket qua truoc khi quay lai Menu
        cout << "\nNhan Enter de tiep tuc...";
        cin.get();
    }
    return 0;
}
